#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdlib.h> // atexit
#include <math.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

// speed in pixels/second
#define SPEED 150

#define DEBUG(var_name, type, val) printf("DEBUG: %s = " type "\n", var_name, val)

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
	float x_vel = 0;
	float y_vel = 0;

	// track input
	// info: SDL_bool is just int, real bool (1-bit) in C is _Bool (from future: bool in stdbool.h)
	_Bool up     = 0;
	_Bool down   = 0;
	_Bool left   = 0;
	_Bool right  = 0;
	_Bool sprint = 0;

	// to handle events
	_Bool close_req = SDL_FALSE;

	// animation loop
	while (1) {

		// process events
		SDL_Event event;
		while (SDL_PollEvent(&event)) {

			switch (event.type) {

				case SDL_QUIT:
					close_req = SDL_TRUE;
					break;
				// case SDL_KEYDOWN:
				// 	switch (event.key.keysym.scancode) {

				// 		case SDL_SCANCODE_W:
				// 		case SDL_SCANCODE_UP:
				// 			up = 1;
				// 			break;
				// 		case SDL_SCANCODE_S:
				// 		case SDL_SCANCODE_DOWN:
				// 			down = 1;
				// 			break;
				// 		case SDL_SCANCODE_A:
				// 		case SDL_SCANCODE_LEFT:
				// 			left = 1;
				// 			break;
				// 		case SDL_SCANCODE_D:
				// 		case SDL_SCANCODE_RIGHT:
				// 			right = 1;
				// 			break;
				// 	}
				// 	break;
				// case SDL_KEYUP:
				// 	switch (event.key.keysym.scancode) {

				// 		case SDL_SCANCODE_W:
				// 		case SDL_SCANCODE_UP:
				// 			up = 0;
				// 			break;
				// 		case SDL_SCANCODE_S:
				// 		case SDL_SCANCODE_DOWN:
				// 			down = 0;
				// 			break;
				// 		case SDL_SCANCODE_A:
				// 		case SDL_SCANCODE_LEFT:
				// 			left = 0;
				// 			break;
				// 		case SDL_SCANCODE_D:
				// 		case SDL_SCANCODE_RIGHT:
				// 			right = 0;
				// 			break;
				// 	}
				// 	break;

					// ^ above is headache lot of stuff, but maybe useful in other situations
				case SDL_KEYDOWN:
				case SDL_KEYUP: {
					const Uint8* state = SDL_GetKeyboardState(NULL);
					up     = state[SDL_SCANCODE_UP]     || state[SDL_SCANCODE_W];
					down   = state[SDL_SCANCODE_DOWN]   || state[SDL_SCANCODE_S];
					left   = state[SDL_SCANCODE_LEFT]   || state[SDL_SCANCODE_A];
					right  = state[SDL_SCANCODE_RIGHT]  || state[SDL_SCANCODE_D];
					//sprint = state[SDL_SCANCODE_LSHIFT] || state[SDL_SCANCODE_RSHIFT];
					sprint = SDL_GetModState() & (KMOD_LSHIFT | KMOD_RSHIFT);
					break;
				}
			}
		}

		if (close_req)
			break;

		// determine velocity
		x_vel = SPEED * ((left && !right) ? -1 : (right && !left));
		y_vel = SPEED * ((up && !down) ? -1 : (down && !up));

		// update positions
		x_pos += x_vel / (60 - sprint * 40);
		y_pos += y_vel / (60 - sprint * 40);

		// collision detection with bounds
		x_pos = (x_pos >= WINDOW_WIDTH - dest.w) ? (WINDOW_WIDTH - dest.w) : (x_pos * (x_pos >= 0));
		y_pos = (y_pos >= WINDOW_HEIGHT - dest.h) ? (WINDOW_HEIGHT - dest.h) : (y_pos * (y_pos >= 0));
		
		// set positions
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