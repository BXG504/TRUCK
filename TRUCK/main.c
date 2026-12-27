#include "raylib.h"
#include "raygui.h"
#include <stdio.h>
#include <string.h>
#include "func.h"


int main(void) {

	Image image = LoadImage(".\\assets\\origin.png");
	InitWindow(image.width, image.height, "test");
	Texture background = LoadTextureFromImage(image);
	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		BeginDrawing();

		/*-----drawing-----*/
		DrawTextureEx(background, (Vector2) { 0, 0 }, 0, 1, WHITE);

		GuiPanel((Rectangle) { 22, 30, 476, 278 }, "Truck's status"); // A
		GuiPanel((Rectangle) { 524, 30, 476, 278 }, "Goods' modify"); // E(BCD)
		GuiPanel((Rectangle) { 1026, 30, 272, 278 }, "List modify"); // J(FGH)
		GuiPanel((Rectangle) { 1026, 308, 272, 476 }, "List modify"); // I

		/*-----responding-----*/

		// btnB(add goods)
		if (GuiButton((Rectangle) { 860, 67, 120, 62 }, "ADD")) { PrintGoodsInfo(); }
		// btnC(del goods)
		if (GuiButton((Rectangle) { 860, 147, 120, 62 }, "DEL")) {}
		// btnD(modify goods)
		if (GuiButton((Rectangle) { 860, 227, 120, 62 }, "MODIFY")) {}
		// btnF(sort by m)
		if (GuiButton((Rectangle) { 1048, 67, 228, 64 }, "SORT BY M")) {}
		// btnG(sort by limit) 
		if (GuiButton((Rectangle) { 1048, 147, 228, 62 }, "SORT BY LIMIT")) {}
		// btnG(sort by calss)
		if (GuiButton((Rectangle) { 1048, 227, 228, 62 }, "SORT BY CLALS")) {}

		EndDrawing();
		if (IsKeyDown(KEY_ESCAPE))break;
	}
	UnloadTexture(background);
	UnloadImage(image);
	CloseWindow();
	return 0;
}