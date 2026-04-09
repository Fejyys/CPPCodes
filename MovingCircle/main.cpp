
// SDL
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>

// standard
#include <iostream>
#include <sstream>
#include <array>
#include <vector>

void drawCircle(SDL_Rect& center, int Xdir, int Ydir, SDL_Renderer* ren)
{
	int n = 1081, N = 1080;
	int eltolas = 0;
	if (Xdir || Ydir)
	{
		n = 540;
		if (Xdir == 1 && Ydir == 1) eltolas = -135;
		else if (Xdir == -1 && Ydir == 1) eltolas = 135;
		else if (Xdir == 1 && Ydir == -1) eltolas = -405;
		else if (Xdir == -1 && Ydir == -1) eltolas = 405;
		else eltolas = Xdir * 270 + (Ydir <= 0) * 540;


	}

	std::vector<SDL_Point> points;
	for (int i = eltolas; i < n+eltolas; i++)
	{
		SDL_Point temp;
		temp.x = 50 * cos(i * 2 * M_PI / N) + center.x+20;
		temp.y = 50 * sin(i * 2 * M_PI / N) + center.y+20;
		points.push_back(temp);
	}
	SDL_RenderDrawLines(ren, points.data(), n);
}
int main(int argc, char* args[])
{

	SDL_LogSetPriority(SDL_LOG_CATEGORY_ERROR, SDL_LOG_PRIORITY_ERROR);
	if (SDL_Init(SDL_INIT_VIDEO) == -1)
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "[SDL initialization] Error during the SDL initialization: %s", SDL_GetError());
		return 1;
	}

	std::atexit(SDL_Quit);

	const int WindowW = 800, WindowH = 600;
	SDL_Window* win = nullptr;
	win = SDL_CreateWindow("SDL EVENTS!",	
		100,								
		100,								
		WindowW,							
		WindowH,							
		SDL_WINDOW_SHOWN);					


	
	if (win == nullptr)
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "[Window creation] Error during the SDL initialization: %s", SDL_GetError());
		return 1;
	}

	

	SDL_Renderer* ren = nullptr;
	ren = SDL_CreateRenderer(	win,
								-1,
									
								SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);	
																						
	if (ren == nullptr)
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "[Renderer creation] Error during the creation of an SDL renderer: %s", SDL_GetError());
		SDL_DestroyWindow(win);
		return 1;
	}



	bool quit = false;	
	SDL_Event ev;		
	int Xdir = 0;
	int Ydir = 0;
	int prevtime = SDL_GetTicks();
	SDL_Rect rect;
	rect.x = WindowW / 2 -20;
	rect.y = WindowH / 2 - 20;
	rect.w = 40;
	rect.h = 40;
	
	while (!quit)
	{

		while (SDL_PollEvent(&ev))
		{
			switch (ev.type)
			{
			case SDL_QUIT:
				quit = true;
				break;
			case SDL_KEYDOWN:
				switch (ev.key.keysym.sym)
				{
				case SDLK_ESCAPE:
					quit = true;
					break;
				case SDLK_w:
				case SDLK_UP:
					Ydir = -1;
					break;
				case SDLK_d:
				case SDLK_RIGHT:
					Xdir = 1;
					break;
				case SDLK_s:
				case SDLK_DOWN:
					Ydir = 1;
					break;
				case SDLK_a:
				case SDLK_LEFT:
					Xdir = -1;
					break;
				}
				break;
			case SDL_KEYUP:
				switch (ev.key.keysym.sym)
				{
				case SDLK_w:
				case SDLK_UP:
					Ydir =0;
					break;
				case SDLK_d:
				case SDLK_RIGHT:
					Xdir = 0;
					break;
				case SDLK_s:
				case SDLK_DOWN:
					Ydir = 0;
					break;
				case SDLK_a:
				case SDLK_LEFT:
					Xdir = 0;
					break;
				}
			case SDL_MOUSEMOTION:

				break;
			case SDL_MOUSEBUTTONUP:

				break;
			}
		}
		int currtime = SDL_GetTicks();
		float pixels = (currtime - prevtime)*400/1000;
		prevtime = currtime;


		if (rect.x - 30 + round(Xdir * pixels) < 0 || rect.x + 70 + round(Xdir * pixels) >= WindowW) Xdir = 0;
		if (rect.y - 30 + round(Ydir * pixels) < 0 || rect.y + 70 + round(Ydir * pixels) >= WindowH) Ydir = 0;
		rect.x += Xdir* pixels;
		rect.y += Ydir *pixels;

	
		SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
		SDL_RenderClear(ren);

		

		SDL_SetRenderDrawColor(ren, 128, 128, 128, 255);
		drawCircle(rect, Xdir, Ydir, ren);
		SDL_RenderFillRect(ren, &rect);

		SDL_RenderPresent(ren);
	}


	SDL_DestroyRenderer(ren);
	SDL_DestroyWindow(win);

	return 0;
}
