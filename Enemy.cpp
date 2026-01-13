#include "Enemy.h"
#include <Novice.h>


int Enemy::isAlive = 1;


Enemy::Enemy(float x, float y, float r, float s) {
	posX = x;
	posY = y;
	radius = r;
	speed = s;
}


void Enemy::Update() {
	if (isAlive == 1) {
		posX += speed;

		
		if (posX >= 1280.0f - radius) {
			posX = 1280.0f - radius;
			speed *= -1;
		}
		else if (posX <= radius) {
			posX = radius;
			speed *= -1;
		}
	}
}

// 描画
void Enemy::Draw() {
	if (isAlive == 1) {
		Novice::DrawEllipse((int)posX, (int)posY, (int)radius, (int)radius, 0.0f, 0xFF0000FF, kFillModeSolid);
	}
}