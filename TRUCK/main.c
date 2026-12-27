#include "raylib.h"
#include "raygui.h"
#include <stdio.h>
#include <string.h>

int main(void) {

	Image image = LoadImage(".\\assets\\origin.png");
	InitWindow(image.width, image.height, "test");
	Texture background = LoadTextureFromImage(image);
	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		BeginDrawing();
		DrawTextureEx(background, (Vector2) { 0, 0 }, 0, 1, WHITE);

		DrawRectangleLines(22, 30, 476, 278, BLACK); // A
		DrawRectangleLines(524, 30, 476, 278, BLACK); // E
		DrawRectangleLines(860, 54, 120, 62, BLACK); // B
		DrawRectangleLines(860, 134, 120, 62, BLACK); // C
		DrawRectangleLines(860, 214, 120, 62, BLACK); // D
		DrawRectangleLines(1026, 30, 272, 754, BLACK); // J
		DrawRectangleLines(1048, 52, 228, 64, BLACK);  // F
		DrawRectangleLines(1048, 134, 228, 62, BLACK); // G
		DrawRectangleLines(1048, 214, 228, 62, BLACK); // H
		DrawRectangleLines(1026, 308, 272, 476, BLACK); // I

		EndDrawing();

		if (IsKeyDown(KEY_ESCAPE))break;
	}
	UnloadTexture(background);
	UnloadImage(image);
	CloseWindow();
	return 0;
}