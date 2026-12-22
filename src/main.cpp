#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <SDL.h>

bool IsSolidTile(const std::vector<std::string>& tileMap, int col, int row)
{
	if (row < 0 || row >= tileMap.size()) return false;
	if (col < 0 || col >= tileMap[row].size()) return false;
	return tileMap[row][col] == '#';
}

int main(int argc, char* argv[])
{
	const int windowWidth = 960;
	const int windowHeight = 540;

	std::vector<std::string> tileMap = {
		"........................................",
		"........................................",
		"..........###...............###.........",
		"........................................",
		".....####...........####................",
		"........................................",
		"............####...........####.........",
		"........................................",
		"..####..........####..........####......",
		".........#...........................G..",
		"###############...######################"
	};

	const int tileSize = 48;
	const int mapWidth = static_cast<int>(tileMap[0].size()) * tileSize;
	const int mapHeight = static_cast<int>(tileMap.size()) * tileSize;
	const int mapOffsetY = 12;

	const int playerWidth = 32;
	const int playerHeight = 48;

	const float startX = 100.0f;
	const float startY = 100.0f;

	const float dt = 1.0f / 60.0f;         // 1フレームの時間
	const float moveSpeed = 260.0f;        // ピクセル毎秒
	const float jumpSpeed = 720.0f;
	const float gravity = 1800.0f;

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

	float playerX = startX;
	float playerY = startY;

	float velocityX = 0.0f;
	float velocityY = 0.0f;

	bool onGround = false;

	bool cleared = false;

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
				else if (event.key.keysym.sym == SDLK_r) {
					playerX = startX;
					playerY = startY;
					velocityX = 0.0f;
					velocityY = 0.0f;
					cleared = false;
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
		else if (playerX > mapWidth - playerWidth) playerX = mapWidth - playerWidth;

		{
			int leftCol = static_cast<int>(std::floor(playerX / tileSize));
			int rightCol = static_cast<int>(std::floor((playerX + playerWidth - 0.01f) / tileSize));
			int topRow = static_cast<int>(std::floor((playerY - mapOffsetY) / tileSize));
			int bottomRow = static_cast<int>(std::floor((playerY + playerHeight - mapOffsetY - 0.01f) / tileSize));

			for (int row = topRow; row <= bottomRow; ++row) {
				for (int col = leftCol; col <= rightCol; ++col) {
					if (IsSolidTile(tileMap, col, row)) {
						if (velocityX > 0) {
							playerX = col * tileSize - playerWidth;
						}
						else if (velocityX < 0) {
							playerX = (col + 1) * tileSize;
						}
					}
				}
			}
		}

		velocityY += gravity * dt;
		playerY += velocityY * dt;

		onGround = false;

		{
			int leftCol = static_cast<int>(std::floor(playerX / tileSize));
			int rightCol = static_cast<int>(std::floor((playerX + playerWidth - 0.01f) / tileSize));
			int topRow = static_cast<int>(std::floor((playerY - mapOffsetY) / tileSize));
			int bottomRow = static_cast<int>(std::floor((playerY + playerHeight - mapOffsetY - 0.01f) / tileSize));

			for (int row = topRow; row <= bottomRow; ++row) {
				for (int col = leftCol; col <= rightCol; ++col) {
					if (IsSolidTile(tileMap, col, row)) {
						if (velocityY > 0) {
							playerY = row * tileSize + mapOffsetY - playerHeight;
							velocityY = 0.0f;
							onGround = true;
						}
						else if (velocityY < 0) {
							playerY = (row + 1) * tileSize + mapOffsetY;
							velocityY = 0.0f;
						}
					}
				}
			}
		}

		if (playerY > windowHeight) {
			playerX = startX;
			playerY = startY;
			velocityX = 0.0f;
			velocityY = 0.0f;
		}

		int centerCol = static_cast<int>(std::floor((playerX + playerWidth / 2.0f) / tileSize));
		int centerRow = static_cast<int>(std::floor((playerY + playerHeight / 2.0f - mapOffsetY) / tileSize));
		if (centerRow >= 0 && centerRow < static_cast<int>(tileMap.size()) &&
			centerCol >= 0 && centerCol < static_cast<int>(tileMap[centerRow].size()) &&
			tileMap[centerRow][centerCol] == 'G') {
			cleared = true;
		}

		float cameraX = playerX + playerWidth / 2.0f - windowWidth / 2.0f;
		if (cameraX < 0.0f) cameraX = 0.0f;
		else if (cameraX > mapWidth - windowWidth) cameraX = mapWidth - windowWidth;

		SDL_SetWindowTitle(window, cleared ? "Clear! Press R to restart" : "2DAction");

		if (cleared) {
			SDL_SetRenderDrawColor(renderer, 127, 255, 127, 255);  // クリア時の背景色
		}
		else {
			SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);  // 背景色
		}
		SDL_RenderClear(renderer);

		for (int row = 0; row < tileMap.size(); ++row) {
			for (int col = 0; col < tileMap[row].size(); ++col) {
				if (tileMap[row][col] == '#') {
					SDL_Rect tileRect = { col * tileSize - static_cast<int>(cameraX), row * tileSize + mapOffsetY, tileSize, tileSize };
					SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);  // タイルの色
					SDL_RenderFillRect(renderer, &tileRect);
				}
				else if (tileMap[row][col] == 'G') {
					SDL_Rect tileRect = { col * tileSize - static_cast<int>(cameraX), row * tileSize + mapOffsetY, tileSize, tileSize };
					SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);  // ゴールの色
					SDL_RenderFillRect(renderer, &tileRect);
				}
			}
		}

		SDL_Rect playerRect = { static_cast<int>(playerX - cameraX), static_cast<int>(playerY), playerWidth, playerHeight };
		SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);  // プレイヤーの色
		SDL_RenderFillRect(renderer, &playerRect);

		SDL_RenderPresent(renderer);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	
	return 0;
}