#include <iostream>
#include <SDL.h>

int main(int argc, char* argv[])
{
	const int windowWidth = 960;
	const int windowHeight = 540;

	const int floorHeight = 48;
	const float floorY = windowHeight - floorHeight;

	const float moveSpeed = 260.0f;        // ピクセル毎秒
	const float jumpSpeed = 720.0f;
	const float dt = 1.0f / 60.0f;         // 1フレームの時間

	const float gravity = 1800.0f;

	const int playerWidth = 32;
	const int playerHeight = 48;

	float playerX = 100.0f;
	float playerY = 100.0f;

	float velocityX = 0.0f;
	float velocityY = 0.0f;

	bool onGround = false;

	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
		return 1;
	}

	SDL_Window* window = SDL_CreateWindow(
		"2DAction",              // タイトルバーに出る文字
		SDL_WINDOWPOS_CENTERED,  // x位置。画面の中央
		SDL_WINDOWPOS_CENTERED,  // y位置。画面の中央
		windowWidth,             // 幅
		windowHeight,            // 高さ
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
				else if (event.key.keysym.sym == SDLK_SPACE ||
					event.key.keysym.sym == SDLK_UP ||
					event.key.keysym.sym == SDLK_w) {
					if (onGround) {
						velocityY = -jumpSpeed;
						onGround = false;
					}
				}
			}
		}
		
		const Uint8* keys = SDL_GetKeyboardState(nullptr);

		velocityX = 0.0f;
		
		if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A])  velocityX -= moveSpeed;
		if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) velocityX += moveSpeed;
		
		playerX += velocityX * dt;
		
		if (playerX < 0.0f) playerX = 0.0f;
		else if (playerX > windowWidth - playerWidth) playerX = windowWidth - playerWidth;

		velocityY += gravity * dt;
		playerY += velocityY * dt;
		if (playerY + playerHeight >= floorY) {
			playerY = floorY - playerHeight;
			velocityY = 0.0f;
			onGround = true;
		} else {
			onGround = false;
		}

		SDL_SetRenderDrawColor(renderer, 30, 40, 60, 255);  // 背景の色
		SDL_RenderClear(renderer);

		SDL_Rect floorRect = { 0, (int)floorY, windowWidth, floorHeight };
		SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);  // 床の色
		SDL_RenderFillRect(renderer, &floorRect);

		SDL_Rect playerRect = { (int)playerX, (int)playerY, playerWidth, playerHeight };
		SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);  // プレイヤーの色
		SDL_RenderFillRect(renderer, &playerRect);

		SDL_RenderPresent(renderer);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	
	return 0;
}