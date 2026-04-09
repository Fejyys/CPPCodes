#include "MyApp.h"
#include "SDL_GLDebugMessageCallback.h"
#include <ctime>
#include <cstdlib>
#include <imgui.h>

CMyApp::CMyApp()
{
}

CMyApp::~CMyApp()
{
}

void CMyApp::SetupDebugCallback()
{
	// engedélyezzük és állítsuk be a debug callback függvényt ha debug context-ben vagyunk 
	GLint context_flags;
	glGetIntegerv(GL_CONTEXT_FLAGS, &context_flags);
	if (context_flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
		glDebugMessageControl(GL_DONT_CARE, GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR, GL_DONT_CARE, 0, nullptr, GL_FALSE);
		glDebugMessageCallback(SDL_GLDebugMessageCallback, nullptr);
	}
}

void CMyApp::InitShaders()
{
	m_programID = glCreateProgram();
	AttachShader( m_programID, GL_VERTEX_SHADER, "Shaders/Vert_PosCol.vert" );
	AttachShader( m_programID, GL_FRAGMENT_SHADER, "Shaders/Frag_PosCol.frag" );
	LinkProgram( m_programID );
}

void CMyApp::CleanShaders()
{
	glDeleteProgram( m_programID );
}

void CMyApp::DrawCube(const glm::mat4& matWorld)
{
	// https://registry.khronos.org/OpenGL-Refpages/gl4/html/g;ProgramUniform.xhtml
	glProgramUniformMatrix4fv(m_programID, ul(m_programID, "world"),// erre a helyre töltsünk át adatot
		1,			// egy darab mátrixot
		GL_FALSE,	// NEM transzponálva
		glm::value_ptr(matWorld)); // innen olvasva a 16 x sizeof(float)-nyi adatot

	// - VAO beállítása
	glBindVertexArray(vaoID);

	// - shader bekapcsolasa
	glUseProgram(m_programID);

	// - Uniform paraméterek

	// Rajzolási parancs kiadása
	// https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDrawElements.xhtml
	glDrawElements(GL_TRIANGLES,    // primitív típusa; u.a mint glDrawArrays esetén
		count,			 // mennyi indexet rajzoljunk
		GL_UNSIGNED_INT, // indexek típusa
		nullptr);       // hagyjuk nullptr-en!

	// shader kikapcsolasa
	glUseProgram(0);

	// VAO kikapcsolása
	glBindVertexArray(0);
}

glm::vec3 CMyApp::GetPos(float t) const
{
	//return p1 * (1 - t) + p2 * t;
	//float alpha = t * 2 * M_PI;
	//return 5.f * glm::vec3(0, cos(alpha), sin(alpha));
	//return 5.f * glm::vec3(cos(alpha), t/5, sin(alpha));

	auto q1 = p1 * (1 - t) + p2 * t; // == glm::mix(p1, p2, t)
	auto q2 = p2 * (1 - t) + p3 * t;
	auto q3 = p3 * (1 - t) + p4 * t;

	auto r1 = q1 * (1 - t) + q2 * t;
	auto r2 = q2 * (1 - t) + q3 * t;

	return r1 * (1 - t) + r2 * t;
}

void CMyApp::InitGeometry()
{
	MeshObject<VertexPosColor> meshCPU;

	srand(time(0));

	rnd = rand() % 7 + 4;

	for (int i = 0; i < rnd; i++)
	{
		alpha.push_back(((float)rand() / RAND_MAX) * 2);
		yoffset.push_back(((float)rand() / RAND_MAX) * 7);
	}
	meshCPU.vertexArray = 
	{
		{ glm::vec3( -0.5,  -0.5, -0.5), glm::vec3(0, 0, 0) },
		{ glm::vec3(  0.5,  -0.5, -0.5), glm::vec3(0, 0, 1) },
		{ glm::vec3( -0.5,  -0.5,  0.5), glm::vec3(0, 1, 0) },
		{ glm::vec3(  0.5,  -0.5,  0.5), glm::vec3(0, 1, 1) },
		{ glm::vec3( -0.5,  0.5, -0.5), glm::vec3(1, 0, 0) },
		{ glm::vec3(  0.5,  0.5, -0.5), glm::vec3(1, 0, 1) },
		{ glm::vec3( -0.5,  0.5,  0.5), glm::vec3(1, 1, 0) },
		{ glm::vec3(  0.5,  0.5,  0.5), glm::vec3(1, 1, 1) },
	};

	meshCPU.indexArray =
	{
		0, 1, 2,
		1, 3, 2,
		4,6,5,
		5,6,7,
		2,3,6,
		3,7,6,
		0,6,4,
		0,2,6,
		3,5,7,
		3,1,5,
		0,5,1,
		0,4,5

	};

	// hozzunk létre egy új VBO erőforrás nevet
	glCreateBuffers( 1, &vboID );

	// töltsük fel adatokkal a VBO-t
	glNamedBufferData( vboID,	// a VBO-ba töltsünk adatokat
					   meshCPU.vertexArray.size() * sizeof( VertexPosColor ),		// ennyi bájt nagyságban
					   meshCPU.vertexArray.data(),	// erről a rendszermemóriabeli címről olvasva
					   GL_STATIC_DRAW );	// úgy, hogy a VBO-nkba nem tervezünk ezután írni és minden kirajzoláskor felhasnzáljuk a benne lévő adatokat

	// index puffer létrehozása
	glCreateBuffers( 1, &iboID );
	glNamedBufferData( iboID, meshCPU.indexArray.size() * sizeof( GLuint ), meshCPU.indexArray.data(), GL_STATIC_DRAW );

	count = static_cast<GLsizei>( meshCPU.indexArray.size() );

	// 1 db VAO foglalasa
	glCreateVertexArrays( 1, &vaoID );

	// VBO beallitasa a VAO-hoz, 0. indexen
	glVertexArrayVertexBuffer( vaoID, 0, vboID, 0, sizeof( VertexPosColor ) );

	// attributumok beallitasa
	// 0-as indexu attributum: pozicio
	glEnableVertexArrayAttrib( vaoID, 0 ); // engedélyezzük az attribútumot
	glVertexArrayAttribBinding( vaoID, 0, 0 ); // az attribútumot a 0. indexű VBO-hoz kötjük
	glVertexArrayAttribFormat( vaoID, // a VAO-hoz tartozó attribútumokat állítjuk be
							   0,     // az 0. indexű attribútum
							   3,     // 3 komponens (x, y, z)
							   GL_FLOAT, // az adatok típusa
							   GL_FALSE, // az adatok normalizálva vannak-e
							   offsetof( VertexPosColor, position ) // az attribútum hol kezdődik a sizeof(Vertex)-nyi területen belül
	);

	// 1-es indexu attributum: szin
	glEnableVertexArrayAttrib( vaoID, 1 );
	glVertexArrayAttribBinding( vaoID, 1, 0 );
	glVertexArrayAttribFormat( vaoID, 1, 3, GL_FLOAT, GL_FALSE, offsetof( VertexPosColor, color ) );

	// index buffer beállítása a VAO-hoz
	glVertexArrayElementBuffer( vaoID, iboID );
}
void CMyApp::DrawZ(const glm::mat4& matWorld)
{
	if (doRotate)
	{
		rotation = fmod(m_ElapsedTimeInSec, 2) * M_PI;
	}
	DrawCube(matWorld * glm::rotate(rotation, glm::vec3(0, 1, 0)));
	for (int i = -1; i < 2; i += 2)
	{
		DrawCube(matWorld * glm::rotate(rotation, glm::vec3(0, 1, 0))* glm::translate(glm::vec3(i, -i, 0)));
		DrawCube(matWorld * glm::rotate(rotation, glm::vec3(0, 1, 0)) *  glm::translate(glm::vec3(0, i, 0)));
	}
}
void CMyApp::CleanGeometry()
{
	glDeleteBuffers(1,      &vboID);
	glDeleteBuffers(1,      &iboID);
	glDeleteVertexArrays(1, &vaoID);
}

bool CMyApp::Init()
{
	SetupDebugCallback();

	// törlési szín legyen kékes
	glClearColor(0.125f, 0.25f, 0.5f, 1.0f);

	InitShaders();
	InitGeometry();

	//
	// egyéb inicializálás
	//

	glEnable(GL_CULL_FACE); // kapcsoljuk be a hátrafelé néző lapok eldobását
	glCullFace(GL_BACK);    // GL_BACK: a kamerától "elfelé" néző lapok, GL_FRONT: a kamera felé néző lapok

	glEnable(GL_DEPTH_TEST); // mélységi teszt bekapcsolása (takarás)

	// kamera
	m_camera.SetView(
		glm::vec3(0.0, 0.0, 5.0),// honnan nézzük a színteret	   - eye
		glm::vec3(0.0, 0.0, 0.0),   // a színtér melyik pontját nézzük - at
		glm::vec3(0.0, 1.0, 0.0));  // felfelé mutató irány a világban - up

	m_cameraManipulator.SetCamera( &m_camera );

	return true;
}

void CMyApp::Clean()
{
	CleanShaders();
	CleanGeometry();
}

void CMyApp::Update( const SUpdateInfo& updateInfo )
{
	m_ElapsedTimeInSec = updateInfo.ElapsedTimeInSec;
	m_cameraManipulator.Update( updateInfo.DeltaTimeInSec );
}

void CMyApp::Render()
{
	// töröljük a frampuffert (GL_COLOR_BUFFER_BIT)...
	// ... és a mélységi Z puffert (GL_DEPTH_BUFFER_BIT)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// view és projekciós mátrix
	glProgramUniformMatrix4fv(m_programID, ul(m_programID, "viewProj"), 1, GL_FALSE, glm::value_ptr(m_camera.GetViewProj()));

	// Transzformációs mátrixok
	//glm::mat4 matWorld = glm::translate(glm::vec3(cos(alpha), 0, sin(alpha)));
	glm::mat4 matWorld = glm::identity<glm::mat4>();

	DrawZ(matWorld);


	float beta = (fmod(m_ElapsedTimeInSec,11)) / 11 * 2* M_PI;
	for (int i = 0; i < rnd; i++)
	{
		DrawZ(glm::translate(glm::vec3(sin(beta)*10,cos(beta)*10,0))*glm::translate(glm::vec3(sin(alpha[i]* M_PI)*6,yoffset[i],cos(alpha[i] * M_PI)*6)));
	}

}

void CMyApp::RenderGUI()
{
	//ImGui::ShowDemoWindow();
	if (ImGui::Button("Forogj!", ImVec2( - 5, -5)))
	{
		doRotate = !doRotate;
	}

}

// https://wiki.libsdl.org/SDL2/SDL_KeyboardEvent
// https://wiki.libsdl.org/SDL2/SDL_Keysym
// https://wiki.libsdl.org/SDL2/SDL_Keycode
// https://wiki.libsdl.org/SDL2/SDL_Keymod

void CMyApp::KeyboardDown(const SDL_KeyboardEvent& key)
{	
	if ( key.repeat == 0 ) // Először lett megnyomva
	{
		if ( key.keysym.sym == SDLK_F5 && key.keysym.mod & KMOD_CTRL )
		{
			CleanShaders();
			InitShaders();
		}
		if ( key.keysym.sym == SDLK_F1 )
		{
			GLint polygonModeFrontAndBack[ 2 ] = {};
			// https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGet.xhtml
			glGetIntegerv( GL_POLYGON_MODE, polygonModeFrontAndBack ); // Kérdezzük le a jelenlegi polygon módot! Külön adja a front és back módokat.
			GLenum polygonMode = ( polygonModeFrontAndBack[ 0 ] != GL_FILL ? GL_FILL : GL_LINE ); // Váltogassuk FILL és LINE között!
			// https://registry.khronos.org/OpenGL-Refpages/gl4/html/glPolygonMode.xhtml
			glPolygonMode( GL_FRONT_AND_BACK, polygonMode ); // Állítsuk be az újat!
		}
	}
	m_cameraManipulator.KeyboardDown( key );
}

void CMyApp::KeyboardUp(const SDL_KeyboardEvent& key)
{
	m_cameraManipulator.KeyboardUp( key );
}

// https://wiki.libsdl.org/SDL2/SDL_MouseMotionEvent

void CMyApp::MouseMove(const SDL_MouseMotionEvent& mouse)
{
	m_cameraManipulator.MouseMove( mouse );
}

// https://wiki.libsdl.org/SDL2/SDL_MouseButtonEvent

void CMyApp::MouseDown(const SDL_MouseButtonEvent& mouse)
{
}

void CMyApp::MouseUp(const SDL_MouseButtonEvent& mouse)
{
}

// https://wiki.libsdl.org/SDL2/SDL_MouseWheelEvent

void CMyApp::MouseWheel(const SDL_MouseWheelEvent& wheel)
{
	m_cameraManipulator.MouseWheel( wheel );
}


// a két paraméterben az új ablakméret szélessége (_w) és magassága (_h) található
void CMyApp::Resize(int _w, int _h)
{
	glViewport(0, 0, _w, _h);
	m_camera.SetAspect( static_cast<float>(_w) / _h );
}

// Le nem kezelt, egzotikus esemény kezelése
// https://wiki.libsdl.org/SDL2/SDL_Event

void CMyApp::OtherEvent( const SDL_Event& ev )
{

}