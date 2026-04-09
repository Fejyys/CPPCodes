#pragma once

// GLM
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>

// GLEW
#include <GL/glew.h>

// SDL
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>

// Utils
#include "GLUtils.hpp"
#include "Camera.h"
#include "CameraManipulator.h"

struct SUpdateInfo
{
	float ElapsedTimeInSec = 0.0f; // Program indulása óta eltelt idő
	float DeltaTimeInSec   = 0.0f; // Előző Update óta eltelt idő
};

class CMyApp
{
public:
	CMyApp();
	~CMyApp();

	bool Init();
	void Clean();

	void Update( const SUpdateInfo& );
	void Render();
	void RenderGUI();

	void KeyboardDown(const SDL_KeyboardEvent&);
	void KeyboardUp(const SDL_KeyboardEvent&);
	void MouseMove(const SDL_MouseMotionEvent&);
	void MouseDown(const SDL_MouseButtonEvent&);
	void MouseUp(const SDL_MouseButtonEvent&);
	void MouseWheel(const SDL_MouseWheelEvent&);
	void Resize(int, int);

	void OtherEvent( const SDL_Event& );
protected:
	void SetupDebugCallback();

	//
	// Adat változók
	//

	float m_ElapsedTimeInSec = 0.0f;

	// Kamera
	Camera m_camera;
	CameraManipulator m_cameraManipulator;

	//
	// OpenGL-es dolgok
	//

	// shaderekhez szükséges változók
	GLuint m_programID = 0; // shaderek programja

	// Shaderek inicializálása, és törtlése
	void InitShaders();
	void CleanShaders();

	// Geometriával kapcsolatos változók

	GLuint  vaoID = 0; // vertex array object erőforrás azonosító
	GLuint  vboID = 0; // vertex buffer object erőforrás azonosító
	GLuint  iboID = 0; // index buffer object erőforrás azonosító
	GLsizei count = 0; // mennyi indexet/vertexet kell rajzolnunk
	void DrawCube(const glm::mat4& world);
	void DrawZ(const glm::mat4& world);

	int rnd;
	std::vector<float> yoffset;
	std::vector<float> alpha;
	float rotation = 0;
	glm::vec3 GetPos(float t) const;
	glm::vec3 p1 = glm::vec3(2, 2, 2);
	glm::vec3 p2 = glm::vec3(-2, -2, -2);
	glm::vec3 p3 = glm::vec3(-3, 3, 0);
	glm::vec3 p4 = glm::vec3(4, 1, 1);
	bool doRotate = false;
	// Geometria inicializálása, és törtlése
	void InitGeometry();
	void CleanGeometry();
};

