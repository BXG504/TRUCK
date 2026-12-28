#include "raylib.h"
#include "raygui.h"
#include <stdio.h>
#include <string.h>
#include "btn func.h"

typedef int pos;
#define ID 1
#define M 2
#define LIMIT 3

int main(void) {

	Image image = LoadImage(".\\assets\\origin.png");
	InitWindow(image.width, image.height, "test");
	Texture background = LoadTextureFromImage(image);
	SetTargetFPS(60);

	Rectangle IdBox = { 580, 73, 255, 45 };
	char IdText[MAX_INPUT_CHARS + 1] = "\0";
	Rectangle MBox = { 580, 133, 255, 45 };
	char MText[MAX_INPUT_CHARS + 1] = "\0";
	Rectangle LimitBox = { 620, 193, 215, 45 };
	char LimitText[MAX_INPUT_CHARS + 1] = "\0";
	pos WhereMouse = 0;
	int LetterCount = 0;

	while (!WindowShouldClose()) {
		/* input */
		if (CheckCollisionPointRec(GetMousePosition(), IdBox)) WhereMouse = ID;
		else if (CheckCollisionPointRec(GetMousePosition(), MBox)) WhereMouse = M;
		else if (CheckCollisionPointRec(GetMousePosition(), LimitBox)) WhereMouse = LIMIT;
		else WhereMouse = 0;
		// read
		if (WhereMouse) {
			int key = GetCharPressed();
			while (key > 0 && LetterCount < MAX_INPUT_CHARS) {
				if (WhereMouse == ID) {
					LetterCount = strlen(IdText);
					IdText[LetterCount] = (char)key;
					IdText[LetterCount + 1] = '\0';
					LetterCount++;
				}
				else if (WhereMouse == M) {
					LetterCount = strlen(MText);
					MText[LetterCount] = (char)key;
					MText[LetterCount + 1] = '\0';
					LetterCount++;
				}
				else if (WhereMouse == LIMIT) {
					LetterCount = strlen(LimitText);
					LimitText[LetterCount] = (char)key;
					LimitText[LetterCount + 1] = '\0';
					LetterCount++;
				}
				key = GetCharPressed();
			}
		}
		// backspace
		if (IsKeyPressed(KEY_BACKSPACE)) {
			if (WhereMouse == ID){
				LetterCount = strlen(IdText) - 1;
				if (LetterCount < 0) LetterCount = 0;
				IdText[LetterCount] = '\0';
			}
			else if (WhereMouse == M){
				LetterCount = strlen(MText) - 1;
				if (LetterCount < 0) LetterCount = 0;
				MText[LetterCount] = '\0';
			}
			else if (WhereMouse == LIMIT){
				LetterCount = strlen(LimitText) - 1;
				if (LetterCount < 0) LetterCount = 0;
				LimitText[LetterCount] = '\0';
			}
		}

		BeginDrawing();

		/*--------------------drawing--------------------*/
		DrawTextureEx(background, (Vector2) { 0, 0 }, 0, 1, WHITE);

		GuiSetStyle(DEFAULT, TEXT_SIZE, 24);// SIZE 24
		GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x686868FF); // COLOR BLACK

		/* AEJI btns */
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

		/* input */

		// IdBox
		GuiLabel((Rectangle) { (int)IdBox.x - 40, (int)IdBox.y, 48, 48 }, TextFormat("Id"));
		DrawRectangleRec(IdBox, LIGHTGRAY);
		DrawRectangleLines((int)IdBox.x, (int)IdBox.y, (int)IdBox.width, (int)IdBox.height,
			WhereMouse == ID ? RED : DARKGRAY);
		DrawText(IdText, (int)IdBox.x + 5, (int)IdBox.y + 8, 30, MAROON);
		// MBox
		GuiLabel((Rectangle) { (int)MBox.x - 40, (int)MBox.y, 48, 48 }, TextFormat("M"));
		DrawRectangleRec(MBox, LIGHTGRAY);
		DrawRectangleLines((int)MBox.x, (int)MBox.y, (int)MBox.width, (int)MBox.height,
			WhereMouse == M ? RED : DARKGRAY);
		DrawText(MText, (int)MBox.x + 5, (int)MBox.y + 8, 30, MAROON);
		// LimitBox
		GuiLabel((Rectangle) { 540, (int)LimitBox.y, 130, 48 }, TextFormat("Limit"));
		DrawRectangleRec(LimitBox, LIGHTGRAY);
		DrawRectangleLines((int)LimitBox.x, (int)LimitBox.y, (int)LimitBox.width, (int)LimitBox.height,
			WhereMouse == LIMIT ? RED : DARKGRAY);
		DrawText(LimitText, (int)LimitBox.x + 5, (int)LimitBox.y + 8, 30, MAROON);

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