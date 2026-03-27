#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdlib.h> // atexit
#include <math.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

// speed in pixels/second
#define SPEED 150

int main(int argc, char* argv[])
{
	// Initialize SDL
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
        return 1;
    }

    // Create a window
	SDL_Window* window = SDL_CreateWindow("Hello, SDL2!",
										SDL_WINDOWPOS_CENTERED,
										SDL_WINDOWPOS_CENTERED,
										WINDOW_WIDTH, WINDOW_HEIGHT, 0);

	// create a renderer, which sets up the GPU
	Uint32 render_flags = SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC;
	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, render_flags);

	// load the image into RAM
	const char* image_path = "assets/hello.bmp";
	SDL_Surface* surface = SDL_LoadBMP(image_path);

	// load the image data into VRAM (GPU's memory)
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface); // we don't need surface anymore (frees RAM)

	// destination rectangle
	SDL_Rect dest;

	// put image dimensions in dest
	SDL_QueryTexture(texture, NULL, NULL, &dest.w, &dest.h);

	// scale down the dest that will hold the image (or texture)
	dest.w /= 4;
	dest.h /= 4;

	// start in center of window
	float x_pos = (WINDOW_WIDTH - dest.w) / 2;
	float y_pos = (WINDOW_HEIGHT - dest.h) / 2;

	// velocity
	float x_vel = SPEED;
	float y_vel = SPEED;

	// to handle window close request
	SDL_Event event;

	// animation loop
	while (1) {

		// handle close request
		if (SDL_PollEvent(&event) && event.type == SDL_QUIT)
			break;

		// collision detection with bounds
		x_vel *= ((x_pos <= 0 && !(x_pos = 0)) || (x_pos >= WINDOW_WIDTH - dest.w && (x_pos = WINDOW_WIDTH - dest.w))) ? -1 : 1 ;
		y_vel *= ((y_pos <= 0 && !(y_pos = 0)) || (y_pos >= WINDOW_HEIGHT - dest.h && (y_pos = WINDOW_HEIGHT - dest.h))) ? -1 : 1 ;

		// add a tiny change
		x_pos += x_vel / 60;
		y_pos += y_vel / 60;

		// update position
		dest.x = (int) x_pos;
		dest.y = (int) y_pos;

		// rendering
		SDL_RenderClear(renderer);
		SDL_RenderCopy(renderer, texture, NULL, &dest);
		SDL_RenderPresent(renderer);
				
		// 60fps
		SDL_Delay(1000/60);
	}

	// clean up resources
	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}