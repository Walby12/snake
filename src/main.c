#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"

#define WIDTH  800
#define HEIGHT 800

typedef struct {
  Vector2 pos;
  float velocity;
  Texture2D sprite;
} Snake;

typedef struct {
  Vector2 pos;
  Texture2D sprite;
} Apple;

void move_snake(Snake *snake) {
  if (IsKeyDown(KEY_RIGHT)) snake->pos.x += snake->velocity;
  if (IsKeyDown(KEY_LEFT))  snake->pos.x -= snake->velocity;
  if (IsKeyDown(KEY_UP))    snake->pos.y -= snake->velocity;
  if (IsKeyDown(KEY_DOWN))  snake->pos.y += snake->velocity;
}

void check_bounds(Snake *snake, float scaleX, float scaleY) {
  float drawnW = (float)snake->sprite.width  * scaleX;
  float drawnH = (float)snake->sprite.height * scaleY;

  if (snake->pos.x < 0) snake->pos.x = 0;
  if (snake->pos.y < 0 - 20) snake->pos.y = 0 - 20;
  if (snake->pos.x > WIDTH  - drawnW) snake->pos.x = WIDTH  - drawnW;
  if (snake->pos.y > HEIGHT - drawnH + 30) snake->pos.y = HEIGHT - drawnH + 30;
}

void spawn_apple(Apple *apple) {
  srand(time(0));
  apple->pos.x = (float) rand() / (float) RAND_MAX * 700.0f;
  apple->pos.y = (float) rand() / (float) RAND_MAX * 700.f;
  DrawTextureEx(apple->sprite, apple->pos, 0.0f, 10.0f, WHITE);
}

int main(void) {
  InitWindow(WIDTH, HEIGHT, "Snake Test");
  SetTargetFPS(60);

  float scaleX = 10.0f;
  float scaleY = 10.0f;

  Snake snake = {
    .pos = (Vector2){100.0f, 100.0f},
    .velocity = 8.f,
    .sprite = LoadTexture("assets/snake.png")
  };
  
  Apple apple = {
    .pos = (Vector2){0.0f, 0.0f},
    .sprite = LoadTexture("assets/apple.png")
  };

  while (!WindowShouldClose()) {
    move_snake(&snake);
    check_bounds(&snake, scaleX, scaleY);
    spawn_apple(&apple);

    BeginDrawing();
    ClearBackground(SKYBLUE);

    Rectangle src = { 0.0f, 0.0f, (float)snake.sprite.width, (float)snake.sprite.height };
    Rectangle dest = { snake.pos.x, snake.pos.y,
      snake.sprite.width * scaleX,
      snake.sprite.height * scaleY };
    Vector2 origin = { 0.0f, 0.0f };

    DrawTexturePro(snake.sprite, src, dest, origin, 0.0f, WHITE);
    EndDrawing();
  }

  UnloadTexture(snake.sprite);
  CloseWindow();
  return 0;
}
