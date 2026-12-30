#include "raylib.h"
#include "raygui.h"
#include <stdio.h>
#include <string.h>
#include "btn func.h"

#define ITEM_H 52
#define GAP 8

typedef int position;
enum pos {
	id_box,mass_box,limit_box,other
};

/* input */
Rectangle Id_Box = { 580, 73, 255, 45 };
char Id_Text[MAX_INPUT_CHARS + 1] = "\0";
Rectangle Mass_Box = { 580, 133, 255, 45 };
char Mass_Text[MAX_INPUT_CHARS + 1] = "\0";
Rectangle Limit_Box = { 620, 193, 215, 45 };
char Limit_Text[MAX_INPUT_CHARS + 1] = "\0";

position WhereMouse = 0;
int LetterCount = 0;
int active = -1; // category part

/* scroll */
int selected = -1;
bool IsSelected = false;
bool IsChanged = false;

/* add func */
int model = 0;

void reset() {
	IsSelected = false;
	selected = -1;
	strcpy_s(Id_Text, (unsigned)sizeof(Id_Text), "\0");
	strcpy_s(Mass_Text, (unsigned)sizeof(Mass_Text), "\0");
	strcpy_s(Limit_Text, (unsigned)sizeof(Mass_Text), "\0");
	active = -1;
}

int main(void) {

	node* head = InitList();
	BuildNodes(head, 5);

	Image image = LoadImage(".\\assets\\origin.png");
	InitWindow(image.width, image.height, "test");
	Texture background = LoadTextureFromImage(image);
	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		/* input */
		if (CheckCollisionPointRec(GetMousePosition(), Id_Box)) WhereMouse = id_box;
		else if (CheckCollisionPointRec(GetMousePosition(), Mass_Box)) WhereMouse = mass_box;
		else if (CheckCollisionPointRec(GetMousePosition(), Limit_Box)) WhereMouse = limit_box;
		else WhereMouse = other;
		// read
		if (WhereMouse != other) {
			int key = GetCharPressed();
			while (key > 0 && LetterCount < MAX_INPUT_CHARS) {
				if (WhereMouse == id_box) {
					LetterCount = strlen(Id_Text);
					Id_Text[LetterCount] = (char)key;
					Id_Text[LetterCount + 1] = '\0';
					LetterCount++;
				}
				else if (WhereMouse == mass_box) {
					LetterCount = strlen(Mass_Text);
					Mass_Text[LetterCount] = (char)key;
					Mass_Text[LetterCount + 1] = '\0';
					LetterCount++;
				}
				else if (WhereMouse == limit_box) {
					LetterCount = strlen(Limit_Text);
					Limit_Text[LetterCount] = (char)key;
					Limit_Text[LetterCount + 1] = '\0';
					LetterCount++;
				}
				key = GetCharPressed();
			}
		}
		// backspace
		if (IsKeyPressed(KEY_BACKSPACE)) {
			if (WhereMouse == id_box){
				LetterCount = strlen(Id_Text) - 1;
				if (LetterCount < 0) LetterCount = 0;
				Id_Text[LetterCount] = '\0';
			}
			else if (WhereMouse == mass_box){
				LetterCount = strlen(Mass_Text) - 1;
				if (LetterCount < 0) LetterCount = 0;
				Mass_Text[LetterCount] = '\0';
			}
			else if (WhereMouse == limit_box){
				LetterCount = strlen(Limit_Text) - 1;
				if (LetterCount < 0) LetterCount = 0;
				Limit_Text[LetterCount] = '\0';
			}
		}

		BeginDrawing();
		DrawTextureEx(background, (Vector2) { 0, 0 }, 0, 1, WHITE);

		/* panel drawing */
		GuiSetStyle(DEFAULT, TEXT_SIZE, 24);// size 24
		GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x686868FF); // color black
		GuiPanel((Rectangle) { 22, 30, 476, 278 }, "Truck's status"); // A
		GuiPanel((Rectangle) { 524, 30, 476, 278 }, "Goods' modify"); // E(BCD)
		GuiPanel((Rectangle) { 1026, 30, 272, 278 }, "List modify"); // J(FGH)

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

		// len
		GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x686868FF); // color blace
		GuiLabel((Rectangle) { 36, 272, 220, 24 }, TextFormat("Nums : %d", len)); // len info

		/* print goods' status */
		if (selected != -1 && IsChanged) {
			node* curr = get_1(head, selected);
			strcpy_s(Id_Text, (unsigned)sizeof(Id_Text), curr->id);
			strcpy_s(Mass_Text, (unsigned)sizeof(Limit_Text), f_to_s(curr->m));
			strcpy_s(Limit_Text, (unsigned)sizeof(Limit_Text), f_to_s(curr->limit));
			active = curr->cate;
			IsChanged = false;
		}

		/* input */
		// Id_Box
		GuiLabel((Rectangle) { (int)Id_Box.x - 40, (int)Id_Box.y, 48, 48 }, TextFormat("Id"));
		DrawRectangleRec(Id_Box, LIGHTGRAY);
		DrawRectangleLines((int)Id_Box.x, (int)Id_Box.y, (int)Id_Box.width, (int)Id_Box.height,
			WhereMouse == id_box ? RED : DARKGRAY);
		DrawText(Id_Text, (int)Id_Box.x + 5, (int)Id_Box.y + 8, 30, MAROON);

		// Mass_Box
		GuiLabel((Rectangle) { (int)Mass_Box.x - 40, (int)Mass_Box.y, 48, 48 }, TextFormat("M"));
		DrawRectangleRec(Mass_Box, LIGHTGRAY);
		DrawRectangleLines((int)Mass_Box.x, (int)Mass_Box.y, (int)Mass_Box.width, (int)Mass_Box.height,
			WhereMouse == mass_box ? RED : DARKGRAY);
		DrawText(Mass_Text, (int)Mass_Box.x + 5, (int)Mass_Box.y + 8, 30, MAROON);

		// Limit_Box
		GuiLabel((Rectangle) { 540, (int)Limit_Box.y, 130, 48 }, TextFormat("Limit"));
		DrawRectangleRec(Limit_Box, LIGHTGRAY);
		DrawRectangleLines((int)Limit_Box.x, (int)Limit_Box.y, (int)Limit_Box.width, (int)Limit_Box.height,
			WhereMouse == limit_box ? RED : DARKGRAY);
		DrawText(Limit_Text, (int)Limit_Box.x + 5, (int)Limit_Box.y + 8, 30, MAROON);

		// category part
		GuiSetStyle(DEFAULT, TEXT_SIZE, 24);// size 24
		GuiToggleGroup((Rectangle) { 540, 250, 97, 42 }, "fraglie;normal;prec", &active); // category part

		/* scroll window */
		Vector2  scroll = { 0 };
		Rectangle view = { 0 };
		GuiScrollPanel((Rectangle){ 1026, 308, 272, 476 }, 
			"Goods' list", 
			(Rectangle){0, 0, 250, (len+1)* (ITEM_H + GAP)}, 
			& scroll, & view);

		BeginScissorMode((int)view.x, (int)view.y, (int)view.width, (int)view.height);
		int i = 1;
		for (node* n = head->next; n; n = n->next, i++) {
			Rectangle btn = {
				view.x + scroll.x + 18,
				view.y + scroll.y + i * (ITEM_H + GAP) - 48,
				view.width - 24,
				ITEM_H
			};
			IsSelected = (selected == i);
			if (GuiToggle(btn, n->id, &IsSelected)) { 
				if (selected != i) {
					selected = i;
					printf("selected = %d\n", selected);
					IsChanged = true;
				}
			}
		}
		EndScissorMode();

		/* list operations */
		GuiSetStyle(DEFAULT, TEXT_SIZE, 24);// size 24
		GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x686868FF); // color black

		// btnB(add goods)
		if (!model) {
			if (GuiButton((Rectangle) { 860, 73, 120, 62 }, "ADD")) {
				reset();
				model++;
			}
		}
		else {
			if (GuiButton((Rectangle) { 860, 73, 120, 62 }, "ENSURE")) {
				insert(head, Id_Text, Mass_Text, Limit_Text, active);
				reset();
				model--;
			}
		}
		// btnC(del goods)
		if (GuiButton((Rectangle) { 860, 153, 120, 62 }, "DEL")) {
			del(head, selected);
			reset();
		}
		// btnD(modify goods)
		if (GuiButton((Rectangle) { 860, 233, 120, 62 }, "MODIFY")) {
			modify(head, selected, Id_Text, Mass_Text, Limit_Text, active);
		}
		// btnF(sort by m)
		if (GuiButton((Rectangle) { 1048, 73, 228, 64 }, "SORT BY M")) {
			
			reset();
		}
		// btnG(sort by limit) 
		if (GuiButton((Rectangle) { 1048, 153, 228, 62 }, "SORT BY LIMIT")) {
		
			reset();
		}
		// btnG(sort by calss)
		if (GuiButton((Rectangle) { 1048, 233, 228, 62 }, "SORT BY CLALS")) {
		
			reset();
		}

		EndDrawing();
		if (IsKeyDown(KEY_ESCAPE))break;
	}
	UnloadTexture(background);
	UnloadImage(image);
	CloseWindow();
	return 0;
}