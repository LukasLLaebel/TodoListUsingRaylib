#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "raylib.h"

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define WINDOW_TITLE "TodoList"

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
  SetTargetFPS(60);

  // Text buffer for input
  char textBuffer[128] = "\0";

  // Define layout
  float margin = 20;
  float boxWidth = 500;
  float boxHeight = 50;

  Rectangle inputBounds = {
    20,                     // Adabt from margin
    150,                    // position from top
    boxWidth,               // width
    boxHeight               // height
  };

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

    DrawText("TodoList", boxWidth / 2 + 20 - MeasureText("TodoList", 30) / 2, 50, 30, BLACK);

    // Draw surrounding box for style
    DrawRectangleRoundedLines(
      (Rectangle) {
        inputBounds.x - margin / 2,
        inputBounds.y - margin / 2,
        inputBounds.width + margin,
        inputBounds.height + margin
      }, 
      0.2f, 8, LIGHTGRAY
    );
    // changing fontsize for guitextbox
    GuiSetStyle(DEFAULT, TEXT_SIZE, 10 + GuiGetFont().baseSize*2); 

    // Custom input box
    GuiTextBox(inputBounds, textBuffer, sizeof(textBuffer), true);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}

