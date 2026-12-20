#include <iostream>
#include <SDL.h>

int main(int argc, char* argv[])
{
	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
		return 1;
	}
	SDL_Window* window = SDL_CreateWindow(
		"2DAction",              // タイトルバーに出る文字
		SDL_WINDOWPOS_CENTERED,  // x位置。画面の中央
		SDL_WINDOWPOS_CENTERED,  // y位置。画面の中央
		960,                     // 幅
		540,                     // 高さ
		SDL_WINDOW_SHOWN         // 最初から表示する
	);
	if (!window) {
		std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
		SDL_Quit();
		return 1;
	}
	SDL_Renderer* renderer = SDL_CreateRenderer(
		window,  // さっき作ったウィンドウ
		-1,      // 描画方式はSDLに選ばせる
		SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
	);
	if (!renderer) {
		std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << '\n';
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}
	bool running = true;
	while (running) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT) {
				running = false;
			}
			if (event.type == SDL_KEYDOWN) {
				if (event.key.keysym.sym == SDLK_ESCAPE) {
					running = false;
				}
			}
		}
		SDL_SetRenderDrawColor(renderer, 30, 40, 60, 255);  // 背景の色
		SDL_RenderClear(renderer);
		SDL_Rect rect = { 100, 100, 200, 200 };  // 四角の位置と大きさ
		SDL_SetRenderDrawColor(renderer, 240, 200, 80, 255);  // 四角の色
		SDL_RenderFillRect(renderer, &rect);
		SDL_RenderPresent(renderer);
	}
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}