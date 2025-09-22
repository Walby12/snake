#include <stdio.h>
#include "raylib.h"

#define WIDTH 800.0f
#define HEIGHT 800.0f

typedef struct {
  Vector2 pos;
  int velocity;
  Texture2D sprite;
} Snake;

void move_snake(Snake *snake) {
  if (IsKeyDown(KEY_RIGHT)) snake->pos.x += 6.f;
  if (IsKeyDown(KEY_LEFT)) snake->pos.x -= 6.f;
  if (IsKeyDown(KEY_UP)) snake->pos.y -= 6.f;
  if (IsKeyDown(KEY_DOWN)) snake->pos.y += 6.f;
}

void check_bounds(Snake *snake) {
  if (snake->pos.x >= WIDTH - snake->sprite.width * 10.f) snake->pos.x = WIDTH - snake->sprite.width * 10.f;
  if (snake->pos.x <= 0) snake->pos.x = 0;
}

int main() {
  InitWindow(HEIGHT, WIDTH, "Test");
  SetTargetFPS(60);
  
  Snake snake = {
    (Vector2){(float)100.0f, (float)100.0f},
    0,
    sprite: LoadTexture("assets/snake.png"),
  };

  while(!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(SKYBLUE);
    DrawTextureEx(snake.sprite, snake.pos, 0.0f, 10.0f, RAYWHITE);
    move_snake(&snake);
    check_bounds(&snake);
    EndDrawing();
  }
  UnloadTexture(snake.sprite);
  CloseWindow();
  return 0;
}
