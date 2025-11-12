#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define WINDOW_TITLE "TodoList"

#define MAX_LINES 50
#define MAX_LENGTH 128

char textList[MAX_LINES][MAX_LENGTH]; // <-- Store actual copies of text
int lineCount = 0;

void AddText(const char *newText) {
  if (lineCount < MAX_LINES && strlen(newText) > 0) {
    strncpy(textList[lineCount], newText, MAX_LENGTH - 1);
    textList[lineCount][MAX_LENGTH - 1] = '\0'; // null terminate
    lineCount++;
  }
}

void DrawTextList(int x, int y, int fontSize, Color color) {
  for (int i = 0; i < lineCount; i++) {
    DrawText(textList[i], x, y + i * (fontSize + 10), fontSize, color);
  }
}

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
  SetTargetFPS(60);

  char textBuffer[MAX_LENGTH] = ""; // What the user types
  bool textBoxEditMode = false;

  float margin = 20;
  float boxWidth = 500;
  float boxHeight = 50;

  Rectangle inputBounds = {20, 150, boxWidth, boxHeight};

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawText("TodoList", boxWidth / 2 + 20 - MeasureText("TodoList", 30) / 2,
             50, 30, BLACK);

    // Draw surrounding box for style
    DrawRectangleRoundedLines(
        (Rectangle){inputBounds.x - margin / 2, inputBounds.y - margin / 2,
                    inputBounds.width + margin, inputBounds.height + margin},
        0.2f, 8, LIGHTGRAY);

    GuiSetStyle(DEFAULT, TEXT_SIZE, 10 + GuiGetFont().baseSize * 2);

    // Custom input box
    if (GuiTextBox(inputBounds, textBuffer, sizeof(textBuffer),
                   textBoxEditMode)) {
      textBoxEditMode = !textBoxEditMode;
    }

    // When pressing "Add", add text to the list
    if (GuiButton((Rectangle){20, 170 + boxHeight, 200, 30}, "Add")) {
      AddText(textBuffer);  // Copy text into list
      textBuffer[0] = '\0'; // Clear input field
    }

    // Draw all added texts
    DrawTextList(boxWidth + 50, 100, 20, RED);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
