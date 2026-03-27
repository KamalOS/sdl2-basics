#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdlib.h> // atexit
#include <math.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

// speed in pixels/second
#define SPEED 20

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
	const char* image_path = "assets/cursor.bmp";
	SDL_Surface* surface = SDL_LoadBMP(image_path);

	// load the image data into VRAM (GPU's memory)
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface); // we don't need surface anymore (frees RAM)

	// destination rectangle
	SDL_Rect dest;

	// scale down the dest that will hold the image (or texture)
	dest.w = WINDOW_WIDTH / 4;
	dest.h = WINDOW_HEIGHT / 4;

	// start in center of window
	float x_pos = (WINDOW_WIDTH - dest.w) / 2;
	float y_pos = (WINDOW_HEIGHT - dest.h) / 2;

	// velocity
	float x_vel = 0;
	float y_vel = 0;

	// to reverse speed
	_Bool reverse = 0;
	
	// cursor system styles
	SDL_SystemCursor id[] = {SDL_SYSTEM_CURSOR_CROSSHAIR, SDL_SYSTEM_CURSOR_NO};
	SDL_Cursor* cursor;

	// animation loop
	while (1) {

		// cursor positions relative to window
		int mouse_x, mouse_y;

		// process events
		SDL_Event event;
		_Bool close_req = 0;
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
				case SDL_QUIT:
					close_req = 1;
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == SDL_BUTTON_LEFT) {
						reverse ^= 1;
					}
					break;
				case SDL_MOUSEMOTION:
					mouse_x = event.motion.x;
					mouse_y = event.motion.y;
			}
		}

		if (close_req)
			break;

		// set cursor style
		cursor = SDL_CreateSystemCursor(id[reverse]);
		SDL_SetCursor(cursor);

		// determine distance between mouse and image
		float target_x = x_pos + dest.w / 2.;
		float target_y = y_pos + dest.h / 2.;
		float delta_x = mouse_x - target_x;
		float delta_y = mouse_y - target_y;
		float distance = sqrt(delta_x * delta_x + delta_y * delta_y);

		// a circle area relative to window dimensions (1/4th)
		float zone_radius = pow(WINDOW_WIDTH / 4., 2) + pow(WINDOW_HEIGHT / 4., 2);
		//		   set velocity    	prevent jitter         apply within an area
		x_vel = (delta_x / SPEED) * (distance > 5) * (pow(distance, 2) <= zone_radius);
		y_vel = (delta_y / SPEED) * (distance > 5) * (pow(distance, 2) <= zone_radius);

		// reverse speed if left clicked
		if (reverse) {
			x_vel *= -1;
			y_vel *= -1;
		}

		// update image's positions
		x_pos += x_vel;
		y_pos += y_vel;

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
	SDL_FreeCursor(cursor);
	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}