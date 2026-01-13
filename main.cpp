#include <Novice.h>
#include <math.h>
#include "Enemy.h" 

const char kWindowTitle[] = "GC1B_05_ニシ_タクマ_タイトル";

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	Novice::Initialize(kWindowTitle, 1280, 720);

	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	// プレイヤー
	float playerX = 640.0f;
	float playerY = 600.0f;
	float playerRadius = 32.0f;
	float playerSpeed = 5.0f;

	// 弾
	float bulletX = 0.0f;
	float bulletY = 0.0f;
	float bulletRadius = 8.0f;
	float bulletSpeed = 10.0f;
	int isBulletShot = 0;

	// 敵の生成
	Enemy enemyA(100.0f, 300.0f, 20.0f, 5.0f);
	Enemy enemyB(1180.0f, 500.0f, 32.0f, -5.0f);

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();

		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		/// ↓ 更新処理 ↓ ///

		enemyA.Update();
		enemyB.Update();

		
		if (keys[DIK_W]) {
			playerY -= playerSpeed;
		}
		if (keys[DIK_S]) {
			playerY += playerSpeed;
		}
		if (keys[DIK_A]) {
			playerX -= playerSpeed; 
		}
		if (keys[DIK_D]) {
			playerX += playerSpeed;
		}

		
		if (keys[DIK_SPACE] && isBulletShot == 0) {
			isBulletShot = 1;
			bulletX = playerX;
			bulletY = playerY;
		}

		
		if (isBulletShot == 1) {
			bulletY -= bulletSpeed;
			if (bulletY < -bulletRadius) {
				isBulletShot = 0;
			}
		}

	
		if (keys[DIK_R] && !preKeys[DIK_R]) {
			Enemy::isAlive = 1;
		}

		
		if (Enemy::isAlive == 1 && isBulletShot == 1) {
	
			float distA_X = enemyA.posX - bulletX;
			float distA_Y = enemyA.posY - bulletY;
			float distA = sqrtf(distA_X * distA_X + distA_Y * distA_Y);

			if (distA <= enemyA.radius + bulletRadius) {
				Enemy::isAlive = 0;
				isBulletShot = 0;
			}

			// Bとの判定
			float distB_X = enemyB.posX - bulletX;
			float distB_Y = enemyB.posY - bulletY;
			float distB = sqrtf(distB_X * distB_X + distB_Y * distB_Y);

			if (distB <= enemyB.radius + bulletRadius) {
				Enemy::isAlive = 0;
				isBulletShot = 0;
			}
		}

		/// ↑ 更新処理 ↑ ///

		/// ↓ 描画処理 ↓ ///

		Novice::DrawBox(0, 0, 1280, 720, 0.0f, 0x6688BBFF, kFillModeSolid);

		enemyA.Draw();
		enemyB.Draw();

		Novice::DrawEllipse((int)playerX, (int)playerY, (int)playerRadius, (int)playerRadius, 0.0f, 0x00FF00FF, kFillModeSolid);

		if (isBulletShot == 1) {
			Novice::DrawEllipse((int)bulletX, (int)bulletY, (int)bulletRadius, (int)bulletRadius, 0.0f, 0xFFFFFFFF, kFillModeSolid);
		}

		Novice::ScreenPrintf(0, 0, "enemyA isAlive = %d", Enemy::isAlive);
		Novice::ScreenPrintf(0, 20, "enemyB isAlive = %d", Enemy::isAlive);
		Novice::ScreenPrintf(0, 40, "WASD : player Move");
		Novice::ScreenPrintf(0, 60, "shot : SPACE");
		Novice::ScreenPrintf(0, 80, "enemy respawn : R");

		/// ↑ 描画処理 ↑ ///

		Novice::EndFrame();

		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	Novice::Finalize();
	return 0;
}