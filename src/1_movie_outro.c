#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdlib.h> // atexit, from_future: avoid atexit, maybe bcs not stable
#include <math.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

// speed in pixels/second
#define SPEED 300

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
	if (!window) {
		printf("Could not create window: %s\n", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	// create a renderer, which sets up the GPU
	Uint32 render_flags = SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC;
	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, render_flags);
	if (!renderer) {
		printf("Could not create renderer: %s\n", SDL_GetError());
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	// load the image into RAM
	const char* image_path = "assets/hello.bmp";
	SDL_Surface* surface = SDL_LoadBMP(image_path);
	if (!surface) {
		printf("Failed to load image %s: %s\n", image_path, SDL_GetError());
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
	}

	// load the image data into VRAM (GPU's memory)
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface); // we don't need surface anymore (frees RAM)
	if (!texture) {
		fprintf(stderr, "Could not create texture from surface: %s\n", SDL_GetError());
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	// destination rectangle
	SDL_Rect dest;

	// put image dimensions in dest
	SDL_QueryTexture(texture, NULL, NULL, &dest.w, &dest.h);

	// scale down the dest that will hold the image (or texture)
	dest.w /= 4;
	dest.h /= 4;

	// centre the dest
	dest.x = (WINDOW_WIDTH - dest.w) / 2;

	// put dest in the bottom of the window
	dest.y = WINDOW_HEIGHT;

	// event holder
	SDL_Event event;

	// window close action
	//SDL_bool close = SDL_FALSE;

	// animation loop
	while (1) {

		// get last event from events queue,
		// returns 1 if there is a pending event or 0 if there are none available
		if (SDL_PollEvent(&event)) {
			// window's x button clicked or equivalent action (e.g ALT+F4)
			if (event.type == SDL_QUIT) {
				//close = SDL_TRUE;
				break;
			}
		}

		// return dest back to the bottom when it disappear in the top
		if (dest.y <= -WINDOW_HEIGHT)
			dest.y = WINDOW_HEIGHT;

		// clear
		SDL_RenderClear(renderer);

		// draw the image to the dest
		// double buffering
		SDL_RenderCopy(renderer, texture, NULL, &dest); // draw in back buffer at dest
		SDL_RenderPresent(renderer); // swap the back and front buffer (screen)

		// scroll speed or distance to travel
		dest.y -= SPEED / 60;

		// wait 1/60 sec => 60fps
		SDL_Delay(1000/60);
	}

	// clean up resources
	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}