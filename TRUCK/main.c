#include "raylib.h"
#include "raygui.h"
#include <stdio.h>
#include <string.h>
#include "btn func.h"


int main(void) {

	Image image = LoadImage(".\\assets\\origin.png");
	InitWindow(image.width, image.height, "test");
	Texture background = LoadTextureFromImage(image);
	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		BeginDrawing();

		/*--------------------drawing--------------------*/
		DrawTextureEx(background, (Vector2) { 0, 0 }, 0, 1, WHITE);

		GuiSetStyle(DEFAULT, TEXT_SIZE, 24);// SIZE 24
		GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x686868FF); // COLOR BLACK

		GuiPanel((Rectangle) { 22, 30, 476, 278 }, "Truck's status"); // A
		GuiPanel((Rectangle) { 524, 30, 476, 278 }, "Goods' modify"); // E(BCD)
		GuiPanel((Rectangle) { 1026, 30, 272, 278 }, "List modify"); // J(FGH)
		GuiPanel((Rectangle) { 1026, 308, 272, 476 }, "Goods List "); // I

		/* print truck's status */
		GuiSetStyle(DEFAULT, TEXT_SIZE, 36);// size 36
		// mass
		if (load <= CAPACITY/2.00) GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x008000FF); // color green
		else if (load > CAPACITY / 2.00 && load <= CAPACITY) GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xFFFF00FF); // color yellow
		else GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xFF0000FF); // color red
		GuiLabel((Rectangle) { 36, 76, 220, 24 }, TextFormat("Load : %.2f", load)); // load info
		if (load <= CAPACITY) GuiLabel((Rectangle) { 36, 127, 422, 24 }, TextFormat("Surplus : %.2f",CAPACITY - load)); // normal
		else GuiLabel((Rectangle) { 36, 127, 422, 24 }, TextFormat("! ! ! OVERLOADED ! ! !")); // overload
		// speed
		if (speed <= MAXV && speed >= MINV) GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x008000FF); // color green
		else GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xFF0000FF); // color red
		GuiLabel((Rectangle) { 36, 174, 220, 24 }, TextFormat("Speed : %.2f", speed)); // speed info
		if (speed <= MAXV && speed >= MINV) GuiLabel((Rectangle) { 36, 222, 220, 24 }, TextFormat("Normal")); // normal
		else if (speed < MINV) GuiLabel((Rectangle) { 36, 222, 422, 24 }, TextFormat("! ! ! TOO SLOW ! ! !")); // too slow
		else GuiLabel((Rectangle) { 36, 222, 422, 24 }, TextFormat("! ! ! TOO FAST ! ! !"));
		// len
		GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x686868FF); // COLOR BLACK
		GuiLabel((Rectangle) { 36, 272, 220, 24 }, TextFormat("Nums : %d", len)); // len info

		/*--------------------responding--------------------*/
		GuiSetStyle(DEFAULT, TEXT_SIZE, 16);// SIZE 16
		GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x686868FF); // COLOR BLACK
		// btnB(add goods)
		if (GuiButton((Rectangle) { 860, 73, 120, 62 }, "ADD")) { PrintGoodsInfo(); }
		// btnC(del goods)
		if (GuiButton((Rectangle) { 860, 153, 120, 62 }, "DEL")) {}
		// btnD(modify goods)
		if (GuiButton((Rectangle) { 860, 233, 120, 62 }, "MODIFY")) {}
		// btnF(sort by m)
		if (GuiButton((Rectangle) { 1048, 73, 228, 64 }, "SORT BY M")) {}
		// btnG(sort by limit) 
		if (GuiButton((Rectangle) { 1048, 153, 228, 62 }, "SORT BY LIMIT")) {}
		// btnG(sort by calss)
		if (GuiButton((Rectangle) { 1048, 233, 228, 62 }, "SORT BY CLALS")) {}

		EndDrawing();
		if (IsKeyDown(KEY_ESCAPE))break;
	}
	UnloadTexture(background);
	UnloadImage(image);
	CloseWindow();
	return 0;
}