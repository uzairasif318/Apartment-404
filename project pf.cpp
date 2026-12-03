#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h> 
#include "myconsole.h"
#include "mygraphics.h"
using namespace std;



int tileSize = 60;
int boxSize = 60, stepSize = 60;
int screenWidth = 800, screenHeight = 500;
char status[] = "STATUS: ";
char hidden[] = "HIDDEN";
char exposed[] = "EXPOSED";
COLORREF playerColor = RGB(0, 200, 80);
COLORREF backgroundColor1 = RGB(204, 190, 181);

//declaring all those constants
const int rowCount = 18; //the room is rows 1 to 17
const int maxColCount = 48; //biggest map possible
int colCount = 32;
const int floorTile = 0;
const int wallTile = 1;
const int doorTile = 2;
const int bedTile = 3;
const int evidenceTile = 4;
const int pillowsTile = 5;
const int sideTableTile = 6;
const int sofaTile = 7;
const int armchairTile = 8;
const int cabinetTile = 9;
const int tableTile = 10;
const int chairTile = 11;
const int treeTile = 12;
const int lampPostTile = 13;
const int benchTile = 14;
const int carTile = 15;
const int deskTile = 16;
const int bookshelfTile = 17;
const int tvUnitTile = 18;
const int counterTile = 19;
const int sinkTile = 20;
const int stoveTile = 21;
const int fridgeTile = 22;
const int crateTile = 23;
const int barrelTile = 24;
const int barsTile = 25;
const int slabTile = 26;
const int rackTile = 27;
const int bedroom = 0;
const int diningRoom = 1;
const int outside = 2;
const int livingRoom = 3;
const int kitchen = 4;
const int basement = 5;
const int roomCount = 6;
const int noRoom = -1; //npcRoom value when there is no npc (null value basically)
int room[rowCount][maxColCount];
int currentRoom = bedroom;
const int rugRow = 6, rugCol = 15, rugSize = 7;
const int doorCount = 27;
int doors[doorCount][6] = {
	{bedroom, 1, 21, diningRoom, 16, 21},
	{bedroom, 1, 22, diningRoom, 16, 22},
	{bedroom, 1, 23, diningRoom, 16, 23},
	{diningRoom, 17, 21, bedroom, 2, 21},
	{diningRoom, 17, 22, bedroom, 2, 22},
	{diningRoom, 17, 23, bedroom, 2, 23},
	//bedroom to outside
	{bedroom, 4, 31, outside, 4, 1},
	{bedroom, 5, 31, outside, 5, 1},
	{bedroom, 6, 31, outside, 6, 1},
	{outside, 4, 0, bedroom, 4, 30},
	{outside, 5, 0, bedroom, 5, 30},
	{outside, 6, 0, bedroom, 6, 30},
	//dining room to living room
	{diningRoom, 8, 0, livingRoom, 8, 30},
	{diningRoom, 9, 0, livingRoom, 9, 30},
	{diningRoom, 10, 0, livingRoom, 10, 30},
	{livingRoom, 8, 31, diningRoom, 8, 1},
	{livingRoom, 9, 31, diningRoom, 9, 1},
	{livingRoom, 10, 31, diningRoom, 10, 1},
	//dining room to kitchen
	{diningRoom, 8, 31, kitchen, 8, 1},
	{diningRoom, 9, 31, kitchen, 9, 1},
	{diningRoom, 10, 31, kitchen, 10, 1},
	{kitchen, 8, 0, diningRoom, 8, 30},
	{kitchen, 9, 0, diningRoom, 9, 30},
	{kitchen, 10, 0, diningRoom, 10, 30},
	//basement stairs
	{basement, 8, 0, bedroom, 9, 7},
	{basement, 9, 0, bedroom, 9, 7},
	{basement, 10, 0, bedroom, 9, 7}
};

//start position initially
const int outsideRow = 5, outsideCol = 6;

//logic for where the player spawns when caught (should be in the prev room)
int resetTo[roomCount][3] = {
	{outside, outsideRow, outsideCol}, //bedroom
	{bedroom, 4, 5}, //dining room
	{outside, outsideRow, outsideCol}, //outside
	{diningRoom, 9, 1}, //living room
	{diningRoom, 9, 30}, //kitchen
	{bedroom, 9, 7} //basement
};
const int evidenceCount = 4;
int evidence[evidenceCount][4] = {
	{kitchen, 15, 14, 0},
	{bedroom, 14, 1, 0},
	{diningRoom, 2, 15, 0},
	{livingRoom, 6, 5, 0}
};
int puzzleCounter = 0; //goes up by one every time a puzzle is solved. Once it gets to 4, magic happens ;)
const bool devShortcuts = true; //F9 skips straight to the boss fight because we were struggling to beat our own game...HEAR! HEAR! BEST GAME DAVS IN TOWN
const int puzzlesNeeded = 4;
bool bossDefeated = false; //this shall stay false...even if i play:(
bool carParked = true; //becomes false when det inshal drives away 

//making all those beautiful doors (BETTER YET PORTALS) work
void initDoors()
{
	for (int i = 6; i <= 8; i++) doors[i][2] = colCount - 1;
	for (int i = 9; i <= 11; i++) doors[i][5] = colCount - 2; //enter bedroom
	for (int i = 12; i <= 14; i++) doors[i][5] = colCount - 2; //enter living room
	for (int i = 15; i <= 17; i++) doors[i][2] = colCount - 1;
	for (int i = 18; i <= 20; i++) doors[i][2] = colCount - 1;
	for (int i = 21; i <= 23; i++) doors[i][5] = colCount - 2;
	evidence[0][2] = colCount / 2 - 2;
}

//the suspect's path in the bedroom... such painstakingly long work i crode
const int bedroomPath[][2] = {
	{2,7},{2,8},{2,9},{2,10},{2,11},{2,12},{2,13},{2,14},{2,15},{2,16},{2,17},{2,18},{2,19},{2,20},{2,21},{2,22},{2,23},{2,24},{2,25},{2,26},{2,27},{2,28},{2,29},{2,30},
	{3,30},{4,30},{5,30},{6,30},{7,30},{8,30},{9,30},{10,30},{11,30},{12,30},{13,30},{14,30},{15,30},{16,30},
	{16,29},{16,28},{16,27},{16,26},{16,25},{16,24},{16,23},{16,22},{16,21},
	{15,21},{14,21},
	{14,20},{14,19},{14,18},{14,17},{14,16},{14,15},{14,14},{14,13},
	{15,13},{16,13},
	{16,12},{16,11},{16,10},{16,9},{16,8},{16,7},
	{16,6},{16,5},{16,4},{16,3},{16,2},{15,2},{14,2},{13,2},
	{13,3},{13,4},{13,5},{13,6},{13,7},
	{12,7},{11,7},{10,7},{9,7},{8,7},{7,7},{6,7},
	{5,7},{5,6},{5,5},{5,4},{5,3},{5,2},{4,2},{3,2},
	{3,3},{3,4},{3,5},{3,6},{3,7}
};

//current npc path
const int maxPathCount = 160;
int npcPath[maxPathCount][2];
int npcPathCount = 0;
int npcIndex = 0; //current tile in the path
int npcRoom = noRoom; //room the npc is in
int npcX = 0, npcY = 0;

int npcState = 0; //npc's states. 0 = patrol, 1 = chase, 2  = go back to the path
int npcDR = 0, npcDC = 1; //direction npc is facing. important so it can run after you with murderous intent
const int viewRange = 8; //how far npc can see you
DWORD npcLast = 0; //time of the last step
const DWORD patrolMs = 150, chaseMs = 50; //stepping speed. i loved making him insanely fast

//goggles (so proud of this mechanic!!) (He's a narcissist...dont mind)
const int goggleUseCount = 3; //uses per room
const ULONGLONG goggleMs = 3000; //criminally less time alloted per use
const int noticeRange = 3; //how many tiles away he notices you...(Save me plz)
const int goggleX1 = 660, goggleX2 = 1040;
int goggleUsesLeft[roomCount] = { goggleUseCount, goggleUseCount, goggleUseCount, goggleUseCount, goggleUseCount, goggleUseCount };
bool gogglesOn = false;
bool tipGoggleShown = false, tipDuelShown = false; //each tip is shown once to help the player
void goggleTutorial(int px, int py); //first time in the house
void duelTip(); //first duel
ULONGLONG gogglesStart = 0;
ULONGLONG gogglesBarLast = 0;
bool npcDrawn = false;

//alarm and a red flashing after a failed puzzle
const ULONGLONG alarmMs = 5000; //how long it lasts
const ULONGLONG alarmBlinkMs = 250; //how fast the red blinking is
bool alarmOn = false;
bool alarmRed = false;
ULONGLONG alarmStart = 0, alarmLast = 0;

//the green tint for the goggles
COLORREF greenTint(COLORREF c)
{
	int r = GetRValue(c) * 65 / 100;
	int g = GetGValue(c) + 40;
	int b = GetBValue(c) * 65 / 100;
	if (g > 255) g = 255;
	return RGB(r, g, b);
}

//tint only while the goggles are on
//the red of the alarm
COLORREF redTint(COLORREF c)
{
	int r = GetRValue(c) + 70;
	int g = GetGValue(c) * 55 / 100;
	int b = GetBValue(c) * 55 / 100;
	if (r > 255) r = 255;
	return RGB(r, g, b);
}

//picks the right tint for whatever is going on. alarm beats goggles
COLORREF tintC(COLORREF c)
{
	if (alarmRed) return redTint(c);
	return gogglesOn ? greenTint(c) : c;
}

//drawing... square. pretty self explanatory
void drawSquare(int px, int py, COLORREF color) {
	myRect(px, py, px + boxSize, py + boxSize, color, color);
}

//am i inside the box? suspiciously schrodinger's cat function
void stayInsideBox(int& px, int& py) {

	//keep the player inside
	if (px < 0) px = 0;
	if (py < 0) py = 0;

	//put it back if it got out
	if (px + boxSize > screenWidth) {
		px = screenWidth - boxSize;
	}
	if (py + boxSize > screenHeight) {
		py = screenHeight - boxSize;
	}
}

//detecting collisions...collisions detecting
bool objectCollision(int x, int y, int objx1, int objy1, int objx2, int objy2) {
	if ((x < objx2) && (x + boxSize > objx1) && (y < objy2) && (y + boxSize > objy1)) {
		return true;
	}
	else {
		return false;
	}
}

//checks if the middle of the box is inside a rectangle. nobody calls this one anymore, it's retired
bool inShadow(int px, int py, int ax, int ay, int bx, int by) {

	//fix the corner order in case the inputs are in the wrong order
	int x1 = (ax < bx) ? ax : bx;
	int x2 = (ax < bx) ? bx : ax;
	int y1 = (ay < by) ? ay : by;
	int y2 = (ay < by) ? by : ay;

	int cx = px + boxSize / 2, cy = py + boxSize / 2;
	return cx >= x1 && cx < x2 && cy >= y1 && cy < y2;
}

//graphics time

//one font to rule them all (Impact)
HFONT textFont(int size)
{
	return CreateFontA(size, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, "Impact");
}

//how many pixels wide a line of text is
int textWidth(int size, const char* s)
{
	HWND console = GetConsoleWindow();
	HDC dc = GetDC(console);
	HFONT font = textFont(size);
	HGDIOBJ oldFont = SelectObject(dc, font);
	SIZE extent = {};
	GetTextExtentPoint32A(dc, s, lstrlenA(s), &extent);
	SelectObject(dc, oldFont);
	DeleteObject(font);
	ReleaseDC(console, dc);
	return extent.cx;
}

//it...draws text...what more i say...
void drawText(int x, int y, int size, const char* s, COLORREF color, COLORREF back)
{
	HWND console = GetConsoleWindow();
	HDC dc = GetDC(console);
	HFONT font = textFont(size);
	HGDIOBJ oldFont = SelectObject(dc, font);
	SetTextColor(dc, color);
	SetBkColor(dc, back);
	SetBkMode(dc, OPAQUE);
	TextOutA(dc, x, y, s, lstrlenA(s));
	SelectObject(dc, oldFont);
	DeleteObject(font);
	ReleaseDC(console, dc);
}

//BEHOLD THE SHADOW MECHANISM TO HELP US IN THE DOWN LOW
void drawStatus(bool inShadow) {
	char label[] = "STATUS";
	char hiddenTxt[] = "HIDDEN";
	char exposedTxt[] = "EXPOSED";
	COLORREF panel = RGB(36, 31, 38);
	COLORREF accent = inShadow ? RGB(46, 204, 90) : RGB(214, 48, 48);
	COLORREF accentDark = inShadow ? RGB(20, 100, 45) : RGB(110, 20, 20);

	//in the top wall row so it is not an obstacle
	int x2 = screenWidth - 20, x1 = x2 - 250, y1 = 4, y2 = tileSize - 4;
	int mid = (y1 + y2) / 2;
	myRect(x1, y1, x2, y2, accent, panel);
	drawText(x1 + 20, y1 + (y2 - y1 - 22) / 2, 22, label, RGB(170, 165, 175), panel);
	drawText(x1 + 112, y1 + (y2 - y1 - 22) / 2, 22, inShadow ? hiddenTxt : exposedTxt, accent, panel);
	myEllipse(x2 - 42, mid - 14, x2 - 14, mid + 14, accentDark, accentDark);
	myEllipse(x2 - 36, mid - 8, x2 - 20, mid + 8, accent, accent);
}

//time bar for the goggle. let the player know they need to worry. (a menace to society)
void drawGoggleBar()
{
	COLORREF panel = RGB(36, 31, 38);
	int y1 = 4, y2 = tileSize - 4;
	int bx1 = goggleX1 + 232, bx2 = goggleX2 - 16;
	int by1 = y1 + (y2 - y1) / 2 - 8, by2 = by1 + 16;
	ULONGLONG left = 0;
	if (gogglesOn)
	{
		ULONGLONG e = GetTickCount64() - gogglesStart;
		left = (e >= goggleMs) ? 0 : goggleMs - e;
	}
	COLORREF col = (left < 1000) ? RGB(230, 60, 50) : RGB(60, 220, 110); //red in the last second for dramatic effect
	myRect(bx1, by1, bx2, by2, gogglesOn ? col : RGB(80, 78, 84), panel);
	int w = (int)((bx2 - bx1 - 4) * left / goggleMs);
	if (w > 0)
	{
		myRect(bx1 + 2, by1 + 2, bx1 + 2 + w, by2 - 2, col, col);
	}
}

//the menu key
const int menuHintX1 = 20, menuHintX2 = 220;
//a little reminder that M exists
void drawMenuHint()
{
	char msg[] = "PRESS M FOR MENU";
	COLORREF panel = RGB(36, 31, 38);
	COLORREF accent = RGB(150, 144, 154);
	int y1 = 4, y2 = tileSize - 4;
	myRect(menuHintX1, y1, menuHintX2, y2, accent, panel);
	int mid = (menuHintX1 + menuHintX2) / 2;
	drawText(mid - textWidth(22, msg) / 2, y1 + (y2 - y1 - 22) / 2, 22, msg, RGB(234, 221, 202), panel);
}

//goggle panel: a green dot for every use left, then the time bar
void drawGoggleHUD()
{
	char label[] = "GOGGLES";
	COLORREF panel = RGB(36, 31, 38);
	COLORREF accent = gogglesOn ? RGB(60, 220, 110) : RGB(150, 144, 154);
	int y1 = 4, y2 = tileSize - 4;
	int mid = (y1 + y2) / 2;
	myRect(goggleX1, y1, goggleX2, y2, accent, panel);
	drawText(goggleX1 + 16, y1 + (y2 - y1 - 22) / 2, 22, label, accent, panel);
	for (int i = 0; i < goggleUseCount; i++)
	{
		int cx = goggleX1 + 142 + i * 28;
		if (i < goggleUsesLeft[currentRoom])
			myEllipse(cx - 9, mid - 9, cx + 9, mid + 9, RGB(20, 100, 45), RGB(60, 220, 110)); //uses left
		else
			myEllipse(cx - 9, mid - 9, cx + 9, mid + 9, RGB(70, 68, 74), panel); //used
	}
	drawGoggleBar();
	drawMenuHint(); //redrawn with the rest of the top bar
}

//paints a grey patch. another retiree, drawShadowPools stole its job
void drawShadow(int x1, int y1, int x2, int y2) {
	myRect(x1 - 1, y1, x2 - 300, y2, RGB(102, 96, 99), RGB(102, 96, 99));
}

//basement drawing to get that gloomy stone vibe going
void drawBasementTile(int r, int c)
{
	int t = tileSize;
	int x = c * t, y = r * t;
	int v = (r * 7 + c * 13) % 4; //small differences so the stones are not all the same
	COLORREF mortar = RGB(10, 9, 13);

	if (room[r][c] == wallTile)
	{
		COLORREF brick = RGB(34 + v * 3, 31 + v * 3, 39 + v * 3);
		myRect(x, y, x + t, y + t, mortar, brick);
		myLine(x, y + t / 2, x + t, y + t / 2, mortar); //bricks. thats all.
		int off = (r % 2 == 0) ? t / 3 : 2 * t / 3;
		myLine(x + off, y, x + off, y + t / 2, mortar);
		myLine(x + t - off, y + t / 2, x + t - off, y + t, mortar);
	}
	else if (room[r][c] == doorTile)
	{
		myRect(x, y, x + t, y + t, RGB(74, 4, 4), RGB(74, 4, 4));
	}
	else
	{
		COLORREF stone = RGB(42 + v * 3, 40 + v * 3, 48 + v * 3);
		myRect(x, y, x + t, y + t, RGB(24, 23, 29), stone);
		if ((r * 31 + c * 17) % 11 == 0) //an occasional crack for artistic purposes. #aspiring artist
		{
			myLine(x + t / 4, y + t / 5, x + t / 2, y + t / 2, RGB(20, 19, 24));
			myLine(x + t / 2, y + t / 2, x + t * 3 / 5, y + t * 4 / 5, RGB(20, 19, 24));
		}
	}
}

//paints one square. the room decides what colour the floor and walls get
void drawTile(int r, int c)
{
	int xCoor = c * tileSize;
	int yCoor = r * tileSize;
	if (r == 0)
	{
		//status display
		myRect(xCoor, yCoor, xCoor + tileSize, yCoor + tileSize, RGB(20, 17, 22), RGB(20, 17, 22));
		return;
	}
	if (currentRoom == basement)
	{
		drawBasementTile(r, c);
		return;
	}
	COLORREF wallColor = RGB(150, 121, 105), floorColor = RGB(234, 221, 202);
	if (currentRoom == outside)
	{
		floorColor = RGB(52, 84, 58); //grass
		if (c != 0) wallColor = RGB(24, 52, 34);
	}
	if (currentRoom == livingRoom)
	{
		floorColor = RGB(214, 190, 160); //wooden floor
	}
	if (room[r][c] == wallTile)
	{
		myRect(xCoor, yCoor, xCoor + tileSize, yCoor + tileSize, wallColor, wallColor);
	}
	else if (room[r][c] == doorTile)
	{
		myRect(xCoor, yCoor, xCoor + tileSize, yCoor + tileSize, RGB(74, 4, 4), RGB(74, 4, 4));
	}
	else
	{
		myRect(xCoor, yCoor, xCoor + tileSize, yCoor + tileSize, floorColor, floorColor);
	}
}

//drawing map... this commenting is fun but sometimes i feel
//it seems a bit stupid when i comment things like this
//sorry please dont deduct absolutes best ta
//TA, PLEASE FOCUS ON THE A WORD
void drawMap()
{
	for (int r = 0; r < rowCount; r++)
	{
		for (int c = 0; c < colCount; c++)
		{
			drawTile(r, c);
		}
	}
}

//filling... area...
void fillArea(int r1, int c1, int r2, int c2, int code)
{
	for (int r = r1; r <= r2; r++)
	{
		for (int c = c1; c <= c2; c++)
		{
			room[r][c] = code;
		}
	}
}

//building... shell...
void buildShell(int id)
{
	for (int r = 0; r < rowCount; r++)
	{
		for (int c = 0; c < colCount; c++)
		{
			if (r <= 1 || r == rowCount - 1 || c == 0 || c == colCount - 1)
			{
				room[r][c] = wallTile;
			}
			else
			{
				room[r][c] = floorTile;
			}
		}
	}
	for (int i = 0; i < doorCount; i++)
	{
		if (doors[i][0] == id)
		{
			room[doors[i][1]][doors[i][2]] = doorTile;
		}
	}
	if (id == bedroom)
	{
		fillArea(4, colCount - 1, 6, colCount - 1, doorTile);
	}
}

//take a guess for this function
void drawRug(int row, int col, int tiles)
{
	int x1 = col * tileSize;
	int y1 = row * tileSize;
	int size = tiles * tileSize;
	COLORREF ring[4] = { RGB(120, 60, 75), RGB(169, 92, 104), RGB(234, 200, 190), RGB(169, 92, 104) };
	for (int i = 0; i < 4; i++)
	{
		int inset = i * size / 10;
		myEllipse(x1 + inset, y1 + inset, x1 + size - inset, y1 + size - inset, ring[i], ring[i]);
	}
}

//gimme that bed
void drawBed(int row, int col, int tilesH, int tilesW)
{
	int x1 = col * tileSize;
	int y1 = row * tileSize;
	int x2 = x1 + tilesW * tileSize;
	int y2 = y1 + tilesH * tileSize;
	int midY = (y1 + y2) / 2;
	int head = tileSize / 4;
	myRect(x1, y1, x2, y2, RGB(120, 60, 75), RGB(169, 92, 104));
	myRect(x1, y1, x1 + head, y2, RGB(60, 20, 20), RGB(60, 20, 20));

	int px1 = x1 + head + 4;
	int px2 = x1 + head + tileSize - 4;
	myRect(px1, y1 + 8, px2, midY - 6, RGB(145, 56, 49), RGB(235, 215, 205));
	myRect(px1, midY + 6, px2, y2 - 8, RGB(145, 56, 49), RGB(235, 215, 205));

	int foldX = x1 + head + tileSize + tileSize / 2;
	myLine(foldX, y1, foldX, y2, RGB(120, 60, 75));
	fillArea(row, col, row + tilesH - 1, col + tilesW - 1, bedTile);
}

//need i say more
void drawSideTable(int row, int col)
{
	int x = col * tileSize;
	int y = row * tileSize;
	myRect(x, y, x + tileSize, y + tileSize, RGB(74, 4, 4), RGB(128, 70, 27));
	myLine(x + tileSize / 4, y, x + tileSize / 4, y + tileSize, RGB(74, 4, 4));
	myLine(x + tileSize / 2, y, x + tileSize / 2, y + tileSize, RGB(74, 4, 4));
	myLine(x + 3 * tileSize / 4, y, x + 3 * tileSize / 4, y + tileSize, RGB(74, 4, 4));
	fillArea(row, col, row, col, sideTableTile);
}

// :)
void drawSeatBody(int row, int col, int tilesH, int tilesW, int dir, int cushions)
{
	int x1 = col * tileSize, y1 = row * tileSize;
	int x2 = x1 + tilesW * tileSize, y2 = y1 + tilesH * tileSize;
	int t = tileSize / 3;
	myRect(x1, y1, x2, y2, RGB(60, 90, 110), RGB(60, 90, 110));
	int sx1 = x1 + t, sy1 = y1 + t, sx2 = x2 - t, sy2 = y2 - t;
	if (dir == 0)
	{
		sy1 = y1;
	}
	if (dir == 1)
	{
		sy2 = y2;
	}
	if (dir == 2)
	{
		sx1 = x1;
	}
	if (dir == 3)
	{
		sx2 = x2;
	}
	myRect(sx1, sy1, sx2, sy2, RGB(60, 90, 110), RGB(105, 145, 170));

	for (int i = 1; i < cushions; i++)
	{
		if (dir == 0 || dir == 1)
		{
			int x = sx1 + i * (sx2 - sx1) / cushions;
			myLine(x, sy1, x, sy2, RGB(60, 90, 110));
		}
		else
		{
			int y = sy1 + i * (sy2 - sy1) / cushions;
			myLine(sx1, y, sx2, y, RGB(60, 90, 110));
		}
	}
}

//sofa time
void drawSofa(int row, int col, int length, int dir)
{
	int tilesH = 2, tilesW = length;
	if (dir == 2 || dir == 3)
	{
		tilesH = length;
		tilesW = 2;
	}
	drawSeatBody(row, col, tilesH, tilesW, dir, 3);
	fillArea(row, col, row + tilesH - 1, col + tilesW - 1, sofaTile);
}

//okay im gonna stop commenting the drawing stuff now my bad
void drawArmChair(int row, int col, int dir)
{
	drawSeatBody(row, col, 2, 2, dir, 1);
	fillArea(row, col, row + 1, col + 1, armchairTile);
}

//SIKE, why would i stop...okay sorry.
void drawCabinet(int row, int col, int tilesW)
{
	int x1 = col * tileSize;
	int y1 = row * tileSize;
	int x2 = x1 + tilesW * tileSize;
	int y2 = y1 + tileSize;
	myRect(x1, y1, x2, y2, RGB(74, 4, 4), RGB(128, 70, 27));
	myRect(x1 + 4, y1 + 4, x2 - 4, y2 - 4, RGB(100, 50, 20), RGB(150, 90, 45));
	for (int i = 1; i < tilesW; i++)
	{
		myLine(x1 + i * tileSize, y1, x1 + i * tileSize, y2, RGB(74, 4, 4));
	}
	fillArea(row, col, row, col + tilesW - 1, cabinetTile);
}

//a lamp seen from above, which is just two circles being bright
void drawLamp(int row, int col)
{
	int x = col * tileSize;
	int y = row * tileSize;
	myEllipse(x + 8, y + 8, x + tileSize - 8, y + tileSize - 8, RGB(120, 90, 30), RGB(235, 215, 160));
	myEllipse(x + 20, y + 20, x + tileSize - 20, y + tileSize - 20, RGB(200, 150, 30), RGB(255, 235, 140));
}

//table with a red runner down the middle. very fancy
void drawTable(int row, int col, int tilesH, int tilesW)
{
	int x1 = col * tileSize;
	int y1 = row * tileSize;
	int x2 = x1 + tilesW * tileSize;
	int y2 = y1 + tilesH * tileSize;
	int midY = (y1 + y2) / 2;
	myRect(x1 + 6, y1 + 6, x2 - 6, y2 - 6, RGB(90, 45, 20), RGB(135, 80, 40));
	myRect(x1 + 30, midY - 9, x2 - 30, midY + 9, RGB(120, 40, 35), RGB(175, 70, 60));
	fillArea(row, col, row + tilesH - 1, col + tilesW - 1, tableTile);
}

//dir says which side the backrest goes: 0 bottom, 1 top, 2 right, 3 left
void drawChair(int row, int col, int dir)
{
	int x = col * tileSize;
	int y = row * tileSize;
	myRect(x + 10, y + 10, x + tileSize - 10, y + tileSize - 10, RGB(60, 25, 10), RGB(160, 100, 60));
	if (dir == 0)
	{
		myRect(x + 8, y + tileSize - 18, x + tileSize - 8, y + tileSize - 6, RGB(60, 25, 10), RGB(100, 55, 25));
	}
	else if (dir == 1)
	{
		myRect(x + 8, y + 6, x + tileSize - 8, y + 18, RGB(60, 25, 10), RGB(100, 55, 25));
	}
	else if (dir == 2)
	{
		myRect(x + tileSize - 18, y + 8, x + tileSize - 6, y + tileSize - 8, RGB(60, 25, 10), RGB(100, 55, 25));
	}
	else
	{
		myRect(x + 6, y + 8, x + 18, y + tileSize - 8, RGB(60, 25, 10), RGB(100, 55, 25));
	}
	fillArea(row, col, row, col, chairTile);
}

//the bedroom. also puts a gold dot on the bed once it starts hiding something
void drawBedroom()
{
	drawRug(rugRow, rugCol, rugSize);
	drawBed(6, 1, 7, 6);
	drawSideTable(4, 1);
	drawSideTable(14, 1);
	drawSofa(15, 16, 5, 0);
	drawArmChair(8, 12, 3);
	drawArmChair(8, 23, 2);

	if (puzzleCounter >= puzzlesNeeded && !bossDefeated)
	{
		int cx = 4 * tileSize, cy = 9 * tileSize + tileSize / 2;
		myEllipse(cx - 15, cy - 15, cx + 15, cy + 15, RGB(100, 70, 0), RGB(255, 215, 0));
	}
}

//dining room, dinner for eight and nobody showed up
void drawDining()
{
	drawCabinet(2, 8, 15);
	drawLamp(2, 9);
	drawLamp(2, 21);
	drawTable(8, 8, 3, 15);
	drawChair(7, 12, 1);
	drawChair(7, 15, 1);
	drawChair(7, 18, 1);
	drawChair(11, 12, 0);
	drawChair(11, 15, 0);
	drawChair(11, 18, 0);
	drawChair(9, 7, 3);
	drawChair(9, 23, 2);
}

//living room and study
void drawBookshelf(int row, int col, int tilesW)
{
	int x1 = col * tileSize;
	int y1 = row * tileSize;
	int x2 = x1 + tilesW * tileSize;
	int y2 = y1 + tileSize;
	COLORREF books[4] = { RGB(150, 40, 40), RGB(40, 90, 130), RGB(60, 120, 70), RGB(200, 160, 70) };
	myRect(x1, y1, x2, y2, RGB(60, 30, 12), RGB(100, 55, 25));
	for (int i = 0; i < tilesW * 5; i++)
	{
		int bx1 = x1 + i * tileSize / 5;
		int bx2 = x1 + (i + 1) * tileSize / 5;
		myRect(bx1 + 2, y1 + tileSize / 8, bx2 - 2, y2 - tileSize / 8, books[i % 4], books[i % 4]);
	}
	fillArea(row, col, row, col + tilesW - 1, bookshelfTile);
}

//study desk with one lonely sheet of paper
void drawDesk(int row, int col, int tilesW)
{
	int x1 = col * tileSize;
	int y1 = row * tileSize;
	int x2 = x1 + tilesW * tileSize;
	int y2 = y1 + tileSize;
	myRect(x1, y1 + 4, x2, y2 - 4, RGB(60, 30, 12), RGB(150, 95, 50));
	//paper
	myRect(x2 - tileSize + tileSize / 4, y1 + tileSize / 5, x2 - tileSize / 4, y2 - tileSize / 5,
		RGB(120, 120, 120), RGB(245, 242, 230));
	fillArea(row, col, row, col + tilesW - 1, deskTile);
}

//the fireplace. currently very much not on fire
void drawFirePlace(int row, int col, int tilesW)
{
	int x1 = col * tileSize;
	int y1 = row * tileSize;
	int x2 = x1 + tilesW * tileSize;
	int y2 = y1 + tileSize;
	myRect(x1, y1, x2, y2, RGB(60, 30, 12), RGB(128, 70, 27));
	fillArea(row, col, row, col + tilesW - 1, tvUnitTile);
}

//study on the left, comfy side on the right (s slides it over on wider screens)
void drawLiving()
{
	int s = colCount - 32;

	//study
	drawBookshelf(2, 1, 9);
	drawBookshelf(16, 1, 9);
	drawDesk(6, 3, 4);
	drawLamp(6, 3);
	drawChair(7, 4, 0);

	//living area
	drawRug(5, 16 + s, 7);
	drawArmChair(7, 13 + s, 3);
	drawArmChair(7, 24 + s, 2);
	drawSofa(12, 17 + s, 5, 0);
	drawSideTable(11, 15 + s);
	drawLamp(11, 15 + s);
	drawFirePlace(2, 16 + s, 8);
}

//kitchen
void drawCounter(int row, int col, int tilesW)
{
	int x1 = col * tileSize, y1 = row * tileSize;
	int x2 = x1 + tilesW * tileSize, y2 = y1 + 2 * tileSize;
	myRect(x1, y1, x2, y2, RGB(90, 60, 40), RGB(150, 105, 70)); //wooden counter so fancy
	fillArea(row, col, row + 1, col + tilesW - 1, counterTile);
}

//let that sink in... literally
void drawSink(int row, int col, int tilesW)
{
	int t = tileSize;
	int x1 = col * t, y1 = row * t;
	int x2 = x1 + tilesW * t, y2 = y1 + 2 * t;
	int mid = (x1 + x2) / 2;
	myRect(x1 + 4, y1 + 6, x2 - 4, y2 - 6, RGB(100, 108, 115), RGB(196, 202, 208)); //steel surround
	myRect(x1 + t / 3, y1 + t / 4, mid - t / 4, y2 - t / 2, RGB(90, 100, 110), RGB(150, 160, 170)); //basins
	myRect(mid + t / 4, y1 + t / 4, x2 - t / 3, y2 - t / 2, RGB(90, 100, 110), RGB(150, 160, 170));
	int leftDrain = (x1 + t / 3 + mid - t / 4) / 2, rightDrain = (mid + t / 4 + x2 - t / 3) / 2;
	int drainY = (y1 + t / 4 + y2 - t / 2) / 2, d = t / 7;
	myEllipse(leftDrain - d, drainY - d, leftDrain + d, drainY + d, RGB(60, 65, 72), RGB(80, 86, 94));
	myEllipse(rightDrain - d, drainY - d, rightDrain + d, drainY + d, RGB(60, 65, 72), RGB(80, 86, 94));
	myRect(mid - t / 10, y2 - t, mid + t / 10, y2 - t / 4, RGB(70, 76, 84), RGB(225, 230, 235)); //tap
	myEllipse(mid - t / 5, y2 - t / 2, mid + t / 5, y2 - t / 10, RGB(70, 76, 84), RGB(225, 230, 235));
	fillArea(row, col, row + 1, col + tilesW - 1, sinkTile);
}

//Gonna be making that mutton karahi
void drawStove(int row, int col, int tilesW)
{
	int t = tileSize;
	int x1 = col * t, y1 = row * t;
	int x2 = x1 + tilesW * t, y2 = y1 + 2 * t;
	myRect(x1 + 4, y1 + 4, x2 - 4, y2 - 4, RGB(20, 20, 22), RGB(52, 52, 58));
	int across = tilesW / 2;
	for (int i = 0; i < across * 2; i++)
	{
		int cx = x1 + (2 * (i % across) + 1) * (x2 - x1) / (2 * across);
		int cy = y1 + t / 2 + (i / across) * t;
		myEllipse(cx - t * 2 / 5, cy - t * 2 / 5, cx + t * 2 / 5, cy + t * 2 / 5, RGB(140, 140, 148), RGB(24, 24, 28));
		myEllipse(cx - t / 6, cy - t / 6, cx + t / 6, cy + t / 6, RGB(140, 140, 148), RGB(70, 70, 76));
	}
	fillArea(row, col, row + 1, col + tilesW - 1, stoveTile);
}

//fridge from above. no snacks, we checked
void drawFridge(int row, int col)
{
	int t = tileSize;
	int x1 = col * t, y1 = row * t;
	int x2 = x1 + 3 * t, y2 = y1 + 2 * t;
	myRect(x1, y1, x2, y2, RGB(110, 116, 124), RGB(228, 232, 236));
	myRect(x1 + t / 4, y1 + t / 4, x2 - t / 4, y2 - t / 2, RGB(180, 186, 194), RGB(240, 243, 246));
	myRect(x1 + t / 2, y2 - t / 5, x2 - t / 2, y2 - t / 12, RGB(70, 76, 84), RGB(130, 136, 146));
	fillArea(row, col, row + 1, col + 2, fridgeTile);
}

//same counter, just standing up
void drawSideCounter(int row, int col, int tilesH)
{
	int x1 = col * tileSize, y1 = row * tileSize;
	int x2 = x1 + 2 * tileSize, y2 = y1 + tilesH * tileSize;
	myRect(x1, y1, x2, y2, RGB(90, 60, 40), RGB(150, 105, 70));
	fillArea(row, col, row + tilesH - 1, col + 1, counterTile);
}

//only paint, so you can walk all over it
void drawKitchenRug(int row, int col, int tilesH, int tilesW)
{
	int t = tileSize;
	int x1 = col * t, y1 = row * t;
	int x2 = x1 + tilesW * t, y2 = y1 + tilesH * t;
	myRect(x1, y1, x2, y2, RGB(120, 60, 75), RGB(169, 92, 104));
	myRect(x1 + t / 2, y1 + t / 2, x2 - t / 2, y2 - t / 2, RGB(120, 60, 75), RGB(234, 200, 190));
	myRect(x1 + t, y1 + t, x2 - t, y2 - t, RGB(120, 60, 75), RGB(190, 120, 125));
}

//i hope these draw functions are self explanatory i dont wanna
//over explain here
void drawRound(int cx, int cy, int r, COLORREF outer, COLORREF inner)
{
	myEllipse(cx - r, cy - r, cx + r, cy + r, RGB(60, 60, 66), outer);
	myEllipse(cx - r * 3 / 5, cy - r * 3 / 5, cx + r * 3 / 5, cy + r * 3 / 5, RGB(60, 60, 66), inner);
}

//two slots, zero bread
void drawToaster(int row, int col)
{
	int t = tileSize;
	int x = col * t, y = row * t;
	myRect(x, y + t / 3, x + 2 * t, y + t * 5 / 3, RGB(80, 85, 95), RGB(205, 210, 218));
	myRect(x + t / 4, y + t * 3 / 5, x + t * 7 / 4, y + t * 4 / 5, RGB(30, 30, 34), RGB(45, 40, 40)); //slots
	myRect(x + t / 4, y + t * 6 / 5, x + t * 7 / 4, y + t * 7 / 5, RGB(30, 30, 34), RGB(45, 40, 40));
}

//the only living thing in this kitchen
void drawPlant(int row, int col)
{
	int t = tileSize;
	int x = col * t + t, y = row * t + t;
	drawRound(x, y, t * 9 / 10, RGB(150, 75, 45), RGB(90, 55, 35)); //pot
	myEllipse(x - t * 3 / 4, y - t / 4, x, y + t / 4, RGB(20, 70, 35), RGB(50, 135, 65)); //leaves
	myEllipse(x, y - t / 4, x + t * 3 / 4, y + t / 4, RGB(20, 70, 35), RGB(50, 135, 65));
	myEllipse(x - t / 4, y - t * 3 / 4, x + t / 4, y, RGB(20, 70, 35), RGB(75, 160, 80));
	myEllipse(x - t / 4, y, x + t / 4, y + t * 3 / 4, RGB(20, 70, 35), RGB(75, 160, 80));
	fillArea(row, col, row + 1, col + 1, counterTile);
}

//a very round bin
void drawBin(int row, int col)
{
	int t = tileSize;
	drawRound(col * t + t, row * t + t, t * 4 / 5, RGB(105, 112, 122), RGB(150, 158, 168));
	fillArea(row, col, row + 1, col + 1, counterTile);
}

//cutting board with a bloody knife... ominous
void drawCuttingBoard(int row, int col)
{
	int t = tileSize;
	int x = col * t, y = row * t;
	COLORREF blood = RGB(165, 8, 8);
	myRect(x, y + t / 6, x + 4 * t, y + t * 11 / 6, RGB(110, 70, 35), RGB(215, 175, 120));
	myEllipse(x + t / 4, y + t * 6 / 5, x + t * 5 / 4, y + t * 17 / 10, blood, blood);
	int top = y + t / 2, bottom = y + t * 21 / 20;
	COLORREF steel = RGB(215, 220, 228);
	myRect(x + t, top, x + t * 5 / 2, bottom, steel, steel);
	int tip = t / 2;
	for (int i = 0; i < tip; i++)
	{
		int h = (bottom - top) * i / tip;
		myLine(x + t - tip + i, bottom - h, x + t - tip + i, bottom, blood);
	}
	myRect(x + t, (top + bottom) / 2, x + t * 8 / 5, bottom, blood, blood);
	myEllipse(x + t * 4 / 5, top + t / 4, x + t * 6 / 5, bottom, blood, blood);
	myEllipse(x + t * 17 / 10, top, x + t * 19 / 10, top + t / 5, blood, blood);
	myRect(x + t * 5 / 2, top - t / 20, x + t * 7 / 2, bottom + t / 20, RGB(30, 20, 15), RGB(60, 40, 30));
	myEllipse(x + t * 2, y + t * 4 / 3, x + t * 23 / 10, y + t * 49 / 30, blood, blood);
	myEllipse(x + t * 5 / 2, y + t * 3 / 2, x + t * 8 / 3, y + t * 5 / 3, blood, blood);
	myEllipse(x + t / 5, y + t * 2 / 5, x + t * 2 / 5, y + t * 3 / 5, blood, blood);
}

//puts the whole kitchen together and keeps the stove and sink centred
void drawKitchen()
{
	int longW = (colCount % 2 == 0) ? 8 : 7;
	int longCol = (colCount - longW) / 2;

	drawCounter(2, 1, colCount - 2);
	drawStove(2, longCol, longW);
	drawFridge(2, colCount - 4);
	drawCounter(15, 1, colCount - 2);
	drawSink(15, longCol, longW);
	drawSideCounter(4, colCount - 3, 11);
	drawToaster(15, 3);
	int spaceStart = longCol + longW;
	drawCuttingBoard(15, spaceStart + (colCount - 1 - spaceStart - 4) / 2);
	drawKitchenRug(7, 9, 5, colCount - 18);
	drawPlant(4, 1);
	drawBin(13, 1);
}

//outside area (if youre reading this before playing the game, please go to the top right of the outside
//before reading the rest of this. we've left you an easter egg
void drawStoneTile(int row, int col)
{
	int x = col * tileSize;
	int y = row * tileSize;
	myRect(x, y, x + tileSize, y + tileSize, RGB(112, 106, 98), RGB(156, 150, 140));
}

//three circles stacked up and we call it a tree
void drawTree(int row, int col)
{
	int x = col * tileSize;
	int y = row * tileSize;
	int t = tileSize;
	myEllipse(x + t * 3 / 60, y + t * 3 / 60, x + t * 57 / 60, y + t * 57 / 60, RGB(12, 44, 22), RGB(26, 92, 44));
	myEllipse(x + t * 12 / 60, y + t * 10 / 60, x + t * 48 / 60, y + t * 44 / 60, RGB(26, 92, 44), RGB(52, 138, 68));
	myEllipse(x + t * 22 / 60, y + t * 18 / 60, x + t * 36 / 60, y + t * 30 / 60, RGB(52, 138, 68), RGB(88, 176, 98));
	fillArea(row, col, row, col, treeTile);
}

//a glow on the ground with the bulb in the middle
void drawStreetLamp(int row, int col)
{
	int x = col * tileSize;
	int y = row * tileSize;
	int t = tileSize;
	myEllipse(x + t * 6 / 60, y + t * 6 / 60, x + t * 54 / 60, y + t * 54 / 60, RGB(78, 92, 70), RGB(78, 92, 70));
	myEllipse(x + t * 18 / 60, y + t * 18 / 60, x + t * 42 / 60, y + t * 42 / 60, RGB(110, 90, 30), RGB(240, 220, 140));
	myEllipse(x + t * 25 / 60, y + t * 25 / 60, x + t * 35 / 60, y + t * 35 / 60, RGB(80, 60, 10), RGB(255, 245, 190));
	fillArea(row, col, row, col, lampPostTile);
}

//a seat and a backrest, for suspects who need a break
void drawBench(int row, int col)
{
	int t = tileSize;
	int x1 = col * t + t * 6 / 60, x2 = (col + 2) * t - t * 6 / 60;
	int y1 = row * t + t * 14 / 60, y2 = row * t + t * 46 / 60;
	myRect(x1, y1, x2, y2, RGB(60, 35, 15), RGB(120, 78, 40)); //seat
	myRect(x1, y1, x2, y1 + t * 10 / 60, RGB(60, 35, 15), RGB(90, 55, 28)); //backrest
	fillArea(row, col, row, col + 1, benchTile);
}

//the car's position so it can drive away
void drawCarAt(int left, int top)
{
	int t = tileSize;
	int x1 = left + t * 4 / 60, x2 = left + 3 * t - t * 4 / 60;
	int y1 = top + t * 8 / 60, y2 = top + 2 * t - t * 8 / 60;
	int w = x2 - x1;
	myRect(x1, y1, x2, y2, RGB(90, 10, 10), RGB(190, 30, 30));
	myRect(x1 + w * 28 / 100, y1 + t * 6 / 60, x1 + w * 68 / 100, y2 - t * 6 / 60, RGB(90, 10, 10), RGB(160, 22, 22));
	myRect(x1 + w * 68 / 100, y1 + t * 8 / 60, x1 + w * 78 / 100, y2 - t * 8 / 60, RGB(40, 60, 80), RGB(130, 180, 210));
	myRect(x1 + w * 18 / 100, y1 + t * 8 / 60, x1 + w * 28 / 100, y2 - t * 8 / 60, RGB(40, 60, 80), RGB(110, 150, 180));
	myEllipse(x2 - t * 8 / 60, y1 + t * 6 / 60, x2, y1 + t * 18 / 60, RGB(120, 100, 20), RGB(255, 240, 150));
	myEllipse(x2 - t * 8 / 60, y2 - t * 18 / 60, x2, y2 - t * 6 / 60, RGB(120, 100, 20), RGB(255, 240, 150));
}

//draws the car and makes it solid so you can't walk through it
void drawParkedCar(int row, int col)
{
	drawCarAt(col * tileSize, row * tileSize);
	fillArea(row, col, row + 1, col + 2, carTile);
}

//the front yard: path, lamps, bench, trees and the car
void drawOutside()
{
	for (int r = 3; r <= 7; r++)
	{
		for (int c = 1; c <= 3; c++)
		{
			drawStoneTile(r, c);
		}
	}
	for (int c = 4; c <= 22; c++)
	{
		drawStoneTile(5, c);
	}

	drawStreetLamp(3, 1);
	drawStreetLamp(7, 1);
	drawBench(7, 12);
	if (carParked) drawParkedCar(11, 22);

	int trees[][2] = { {2,6}, {2,12}, {2,18}, {2,24}, {14,5}, {14,11}, {14,17}, {15,29}, {9,8}, {9,17}, {11,28} };
	for (int i = 0; i < (int)(sizeof(trees) / sizeof(trees[0])); i++)
	{
		drawTree(trees[i][0], trees[i][1]);
	}
	if (colCount >= 34)
	{
		drawTree(3, colCount - 3);
		drawTree(9, colCount - 3);
		drawTree(14, colCount - 3);
	}
}


//shrinks or grows a size that was made for 60 pixel tiles
int bsc(int v) { return v * tileSize / 60; }

//drawing that fancy boss room lighting
void drawFloorGlow(int row, int col)
{
	int t = tileSize;
	int cx = col * t + t / 2, cy = row * t + t / 2;
	for (int i = 0; i < 6; i++)
	{
		int rx = 3 * t * (6 - i) / 6;
		int ry = rx / 2;
		COLORREF c = RGB(46 + i * 10, 42 + i * 3, 50 - i * 4);
		myEllipse(cx - rx, cy - ry, cx + rx, cy + ry, c, c);
	}
}

//a stick and some fire
void drawTorch(int row, int col)
{
	int t = tileSize;
	int x = col * t, y = row * t;
	myRect(x + t * 2 / 5, y + t / 2, x + t * 3 / 5, y + t * 9 / 10, RGB(20, 16, 12), RGB(70, 55, 40));
	myEllipse(x + t * 3 / 10, y + t / 10, x + t * 7 / 10, y + t * 6 / 10, RGB(180, 60, 10), RGB(255, 150, 30));
	myEllipse(x + t * 4 / 10, y + t * 2 / 10, x + t * 6 / 10, y + t * 5 / 10, RGB(255, 200, 60), RGB(255, 235, 140));
}

//chain hanging from the top wall... so ominous
void drawChain(int col, int links)
{
	int t = tileSize;
	int x = col * t + t / 2, y = t + t / 4;
	for (int i = 0; i < links; i++)
	{
		myEllipse(x - t / 12, y + i * t / 4, x + t / 12, y + i * t / 4 + t / 3, RGB(14, 14, 18), RGB(96, 98, 108));
	}
	int ey = y + links * t / 4 + t / 6;
	myEllipse(x - t / 5, ey, x + t / 5, ey + t / 3, RGB(14, 14, 18), RGB(70, 72, 82));
}

//Ispiderman. Ispiderman.
void drawCobweb(int x0, int y0, int sx, int sy)
{
	int n = tileSize;
	COLORREF web = RGB(120, 122, 134);
	myLine(x0, y0, x0 + sx * n, y0 + sy * n, web);
	myLine(x0, y0, x0 + sx * n, y0 + sy * n / 3, web);
	myLine(x0, y0, x0 + sx * n / 3, y0 + sy * n, web);
	myLine(x0 + sx * n * 2 / 3, y0, x0, y0 + sy * n * 2 / 3, web);
	myLine(x0 + sx * n / 3, y0, x0, y0 + sy * n / 3, web);
}

//probably water. hopefully water
void drawPuddle(int row, int col, int tilesW, int tilesH)
{
	int t = tileSize;
	int x1 = col * t + t / 6, y1 = row * t + t / 6;
	int x2 = (col + tilesW) * t - t / 6, y2 = (row + tilesH) * t - t / 6;
	int mx = (x1 + x2) / 2, my = (y1 + y2) / 2;
	myEllipse(x1, y1, x2, y2, RGB(14, 20, 30), RGB(22, 32, 46));
	myLine(mx - t / 4, my - t / 10, mx + t / 6, my - t / 10, RGB(60, 80, 100)); //shine
}

//the steps get darker one by one so they look like they go somewhere
void drawStairsUp(int row, int col, int tilesH)
{
	int t = tileSize;
	int x = col * t, y = row * t;
	for (int i = 0; i < 4; i++)
	{
		int g = 120 - i * 25;
		myRect(x + i * t / 4, y, x + (i + 1) * t / 4 + 1, y + tilesH * t, RGB(10, 10, 12), RGB(g, g * 9 / 10, g * 7 / 10));
	}
}

//scattered straw. looks random but it's just math pretending
void drawStraw(int row, int col, int tiles)
{
	int t = tileSize;
	for (int i = 0; i < tiles * 8; i++)
	{
		int x = col * t + (i * 37) % (tiles * t - 6) + 3;
		int y = row * t + (i * 53) % (t - 8) + 4;
		myLine(x, y, x + bsc(14), y + (i % 3 - 1) * bsc(4), RGB(104, 88, 44));
	}
}

//skull and a couple of bones to really get that atmosphere going
void drawBones(int x, int y)
{
	COLORREF bone = RGB(150, 146, 130), dark = RGB(30, 28, 24);
	myEllipse(x, y, x + bsc(20), y + bsc(18), dark, bone);
	myRect(x + bsc(5), y + bsc(15), x + bsc(15), y + bsc(21), dark, bone);
	myEllipse(x + bsc(4), y + bsc(6), x + bsc(9), y + bsc(11), dark, dark);
	myEllipse(x + bsc(11), y + bsc(6), x + bsc(16), y + bsc(11), dark, dark);
	myLine(x + bsc(26), y + bsc(22), x + bsc(48), y + bsc(8), bone);
	myLine(x + bsc(24), y + bsc(8), x + bsc(46), y + bsc(24), bone);
}

//iron chain with links. goes sideways or downwards depending on which side is longer
void drawBars(int row, int col, int tilesH, int tilesW)
{
	int t = tileSize;
	int x1 = col * t, y1 = row * t;
	int x2 = x1 + tilesW * t, y2 = y1 + tilesH * t;
	COLORREF iron = RGB(78, 80, 92), dark = RGB(12, 12, 16);
	if (tilesW >= tilesH)
	{
		int my = (y1 + y2) / 2;
		myRect(x1, my - 4, x2, my + 4, dark, iron);
		for (int x = x1 + t / 4; x < x2; x += t / 2)
		{
			myEllipse(x - 6, my - 9, x + 6, my + 9, dark, iron);
		}
	}
	else
	{
		int mx = (x1 + x2) / 2;
		myRect(mx - 4, y1, mx + 4, y2, dark, iron);
		for (int y = y1 + t / 4; y < y2; y += t / 2)
		{
			myEllipse(mx - 9, y - 6, mx + 9, y + 6, dark, iron);
		}
	}
	fillArea(row, col, row + tilesH - 1, col + tilesW - 1, barsTile);
}

//boxes with an X on them
void drawCrate(int row, int col, int tilesH, int tilesW)
{
	int t = tileSize;
	for (int r = row; r < row + tilesH; r++)
	{
		for (int c = col; c < col + tilesW; c++)
		{
			int x = c * t, y = r * t;
			int shade = ((r + c) % 2) * 10;
			myRect(x + 3, y + 3, x + t - 3, y + t - 3, RGB(24, 15, 8), RGB(92 - shade, 64 - shade, 38 - shade / 2));
			myLine(x + 6, y + 6, x + t - 6, y + t - 6, RGB(50, 32, 18));
			myLine(x + t - 6, y + 6, x + 6, y + t - 6, RGB(50, 32, 18));
		}
	}
	fillArea(row, col, row + tilesH - 1, col + tilesW - 1, crateTile);
}

//a barrel seen from the top
void drawBarrel(int row, int col)
{
	int t = tileSize;
	int x = col * t, y = row * t;
	myEllipse(x + 4, y + 4, x + t - 4, y + t - 4, RGB(25, 14, 8), RGB(88, 55, 30));
	myEllipse(x + t / 5, y + t / 5, x + t - t / 5, y + t - t / 5, RGB(40, 24, 12), RGB(70, 42, 22));
	myEllipse(x + t * 2 / 5, y + t * 2 / 5, x + t * 3 / 5, y + t * 3 / 5, RGB(25, 14, 8), RGB(30, 18, 10));
	fillArea(row, col, row, col, barrelTile);
}

//bottle rack. do not ask what's in the bottles
void drawRack(int row, int col, int tilesW)
{
	int t = tileSize;
	int x1 = col * t, y1 = row * t;
	int x2 = x1 + tilesW * t, y2 = y1 + t;
	COLORREF glass[3] = { RGB(30, 70, 40), RGB(90, 40, 30), RGB(50, 50, 30) };
	myRect(x1, y1, x2, y2, RGB(20, 12, 6), RGB(58, 38, 20));
	for (int i = 0; i < tilesW * 3; i++)
	{
		int bx = x1 + i * t / 3 + t / 6;
		myEllipse(bx - t / 8, y1 + t / 4, bx + t / 8, y2 - t / 4, RGB(10, 10, 10), glass[i % 3]);
	}
	fillArea(row, col, row, col + tilesW - 1, rackTile);
}

//stone table with stains and shackles... we don't talk about it
void drawSlab(int row, int col, int tilesH, int tilesW)
{
	int t = tileSize;
	int x1 = col * t, y1 = row * t;
	int x2 = x1 + tilesW * t, y2 = y1 + tilesH * t;
	myRect(x1 + 4, y1 + 4, x2 - 4, y2 - 4, RGB(14, 13, 17), RGB(66, 66, 76));
	myRect(x1 + 14, y1 + 14, x2 - 14, y2 - 14, RGB(48, 48, 56), RGB(58, 58, 67));
	myEllipse(x1 + t, y1 + t * 2 / 5, x1 + t * 5 / 2, y2 - t * 2 / 5, RGB(50, 4, 6), RGB(84, 8, 10)); //stains
	myEllipse(x1 + 3 * t, y1 + t / 2, x1 + 3 * t + t * 2 / 3, y1 + t, RGB(50, 4, 6), RGB(70, 6, 8));
	myEllipse(x1 + t / 5, y1 + t / 5, x1 + t * 2 / 5, y1 + t * 2 / 5, RGB(14, 14, 18), RGB(96, 98, 108)); //shackles
	myEllipse(x1 + t / 5, y2 - t * 2 / 5, x1 + t * 2 / 5, y2 - t / 5, RGB(14, 14, 18), RGB(96, 98, 108));
	myEllipse(x2 - t * 2 / 5, y1 + t / 5, x2 - t / 5, y1 + t * 2 / 5, RGB(14, 14, 18), RGB(96, 98, 108));
	myEllipse(x2 - t * 2 / 5, y2 - t * 2 / 5, x2 - t / 5, y2 - t / 5, RGB(14, 14, 18), RGB(96, 98, 108));
	fillArea(row, col, row + tilesH - 1, col + tilesW - 1, slabTile);
}

//throws all the creepy stuff into the basement
void drawBasement()
{
	int t = tileSize;
	int w = colCount;

	drawFloorGlow(2, 10);
	drawFloorGlow(2, w - 12);
	drawFloorGlow(16, 22);
	drawPuddle(11, 5, 2, 1);
	drawPuddle(12, 22, 3, 2);
	drawStairsUp(8, 0, 3);
	drawTorch(1, 10);
	drawTorch(1, w - 12);
	drawTorch(17, 22);
	drawChain(14, 4);
	drawChain(16, 5);
	drawCobweb((w - 1) * t, 2 * t, -1, 1);
	drawCobweb((w - 1) * t, 17 * t, -1, -1);
	drawStraw(4, 1, 4);
	drawBones(4 * t + bsc(6), 4 * t + bsc(18));
	drawBars(5, 1, 1, 2);
	drawBars(5, 4, 1, 2);
	drawBars(2, 5, 3, 1);
	drawSlab(8, 13, 2, 5);
	drawCrate(15, 1, 2, 3);
	drawBarrel(16, w - 3);
	drawBarrel(16, w - 4);
	drawBarrel(15, w - 3);
	drawRack(2, w - 8, 6);
}

//shadows for hiding. shape: 0 = rectangle, 1 = circle
//hide me from NUCES...plzzzz
const int shadowCount = 7;
const int shadowRect = 0, shadowRound = 1;
int shadows[shadowCount + 1][6] = {
	{bedroom, 15, 14, 2, 2, shadowRect},
	{diningRoom, 2, 6, 1, 2, shadowRect},
	{livingRoom, 2, 10, 1, 2, shadowRect},
	{livingRoom, 16, 10, 1, 2, shadowRect},
	{kitchen, 4, 3, 2, 2, shadowRound},
	{basement, 2, 1, 2, 4, shadowRect},
	{basement, 13, 1, 2, 3, shadowRect},
	{0, 0, 0, 0, 0, 0}
};

const COLORREF shadowGray = RGB(112, 108, 110);

//drawing shadow pools
void drawShadowPools()
{
	for (int i = 0; i < shadowCount; i++)
	{
		if (shadows[i][0] != currentRoom) continue;
		int x1 = shadows[i][2] * tileSize;
		int y1 = shadows[i][1] * tileSize;
		int x2 = x1 + shadows[i][4] * tileSize;
		int y2 = y1 + shadows[i][3] * tileSize;
		COLORREF shade = (currentRoom == basement) ? RGB(7, 7, 11) : shadowGray;
		if (shadows[i][5] == shadowRound) myEllipse(x1, y1, x2, y2, shade, shade);
		else myRect(x1, y1, x2, y2, shade, shade);
	}
}

//actually drawing the rooms according to where the detective is
void drawScene()
{
	drawMap();
	if (currentRoom == bedroom)
	{
		drawBedroom();
	}
	else if (currentRoom == diningRoom)
	{
		drawDining();
	}
	else if (currentRoom == outside)
	{
		drawOutside();
	}
	else if (currentRoom == livingRoom)
	{
		drawLiving();
	}
	else if (currentRoom == kitchen)
	{
		drawKitchen();
	}
	else if (currentRoom == basement)
	{
		drawBasement();
	}
	drawShadowPools();
}

//drawing those little yellow dots to indicate evidence
//solving makes them green... hopefully
void drawEvidenceMarker(int i)
{
	int x = evidence[i][2] * tileSize;
	int y = evidence[i][1] * tileSize;
	if (evidence[i][3] == 1)
	{
		myEllipse(x + 15, y + 15, x + tileSize - 15, y + tileSize - 15, RGB(100, 70, 0), RGB(60, 170, 90));
	}
	else
	{
		myEllipse(x + 15, y + 15, x + tileSize - 15, y + tileSize - 15, RGB(100, 70, 0), RGB(255, 215, 0));
	}
}

//only the dots that belong in this room
void drawAllEvidence()
{
	for (int i = 0; i < evidenceCount; i++)
	{
		if (evidence[i][0] == currentRoom)
		{
			drawEvidenceMarker(i);
		}
	}
}

//px, py is the player's position
int nearEvidence(int px, int py)
{
	int row = (py + boxSize / 2) / tileSize;
	int col = (px + boxSize / 2) / tileSize;
	for (int i = 0; i < evidenceCount; i++)
	{
		if (evidence[i][0] == currentRoom && abs(evidence[i][1] - row) <= 1 && abs(evidence[i][2] - col) <= 1)
		{
			return i;
		}
	}
	return -1;
}

//same trick as bsc, for the little people
int sc(int v)
{
	return v * tileSize / 60;
}

//drawing the detective!!
void drawDetective(int x, int y)
{
	myEllipse(x + sc(8), y + sc(24), x + sc(52), y + sc(56), tintC(RGB(60, 45, 30)), tintC(RGB(110, 85, 55)));
	myEllipse(x + sc(18), y + sc(8), x + sc(42), y + sc(34), tintC(RGB(60, 45, 30)), tintC(RGB(235, 195, 160)));
	myEllipse(x + sc(16), y + sc(5), x + sc(44), y + sc(22), tintC(RGB(60, 45, 30)), tintC(RGB(90, 70, 45)));
}

//drawing the evil npc :/
void drawNPC(int x, int y)
{
	COLORREF outline = gogglesOn ? RGB(210, 255, 210) : RGB(40, 40, 70); //bright outline in the goggles
	myEllipse(x + sc(8), y + sc(24), x + sc(52), y + sc(56), outline, tintC(RGB(90, 90, 150)));
	myEllipse(x + sc(18), y + sc(8), x + sc(42), y + sc(34), tintC(RGB(60, 45, 30)), tintC(RGB(225, 185, 150)));
}

//NPC time

//putting the npc on his murderous path
void npcSetIndex(int i)
{
	npcIndex = i % npcPathCount;
	npcY = npcPath[npcIndex][0] * tileSize;
	npcX = npcPath[npcIndex][1] * tileSize;
}

//add a tile to the path
void addPathTile(int r, int c)
{
	if (npcPathCount < maxPathCount)
	{
		npcPath[npcPathCount][0] = r;
		npcPath[npcPathCount][1] = c;
		npcPathCount++;
	}
}

//builds a patrol loop around a rectangle, going clockwise from the top left
void rectPath(int r1, int c1, int r2, int c2)
{
	npcPathCount = 0;
	for (int c = c1; c <= c2; c++) addPathTile(r1, c);
	for (int r = r1 + 1; r <= r2; r++) addPathTile(r, c2);
	for (int c = c2 - 1; c >= c1; c--) addPathTile(r2, c);
	for (int r = r2 - 1; r > r1; r--) addPathTile(r, c1);
}

//copy a fixed path into npcPath
void copyPath(const int src[][2], int count)
{
	npcPathCount = 0;
	for (int i = 0; i < count; i++) addPathTile(src[i][0], src[i][1]);
}

//load the patrol path of a room
void copyBedroomPath()
{
	int extra = colCount - 32;
	int pathCount = (int)(sizeof(bedroomPath) / sizeof(bedroomPath[0]));
	npcPathCount = 0;
	for (int i = 0; i < pathCount; i++)
	{
		int r = bedroomPath[i][0], c = bedroomPath[i][1];
		bool prevLeft = (i > 0 && bedroomPath[i - 1][0] == r && bedroomPath[i - 1][1] == 29);
		bool nextLeft = (i + 1 < pathCount && bedroomPath[i + 1][0] == r && bedroomPath[i + 1][1] == 29);
		if (c == 30 && prevLeft)
		{
			for (int k = 0; k < extra; k++) addPathTile(r, 30 + k);
		}
		addPathTile(r, c >= 30 ? c + extra : c);
		if (c == 30 && nextLeft)
		{
			for (int k = extra - 1; k >= 0; k--) addPathTile(r, 30 + k);
		}
	}
}

//loading a path depending on which room it's in
void loadNPCPath(int roomId)
{
	npcPathCount = 0;
	if (roomId == bedroom)
	{
		copyBedroomPath();
	}
	else if (roomId == diningRoom)
	{
		rectPath(3, 5, 14, 26);
	}
	else if (roomId == livingRoom)
	{
		rectPath(4, 2, 14, colCount - 6);
	}
	else if (roomId == kitchen)
	{
		rectPath(5, 5, 13, colCount - 5);
	}
	else if (roomId == basement)
	{
		rectPath(7, 8, 13, colCount - 6);
	}
}

//put the npc in a room, on the path tile farthest from the player to give some breathing room
void spawnNPC(int roomId, int px, int py)
{
	if (bossDefeated)
	{
		npcRoom = noRoom; //he is gone for good :(
		npcState = 0;
		return;
	}
	loadNPCPath(roomId);
	npcState = 0;
	if (npcPathCount == 0)
	{
		npcRoom = noRoom;
		return;
	}
	npcRoom = roomId;

	int pr = (py + boxSize / 2) / tileSize, pc = (px + boxSize / 2) / tileSize;
	int best = 0, bestDist = -1;
	for (int i = 0; i < npcPathCount; i++)
	{
		int d = abs(npcPath[i][0] - pr) + abs(npcPath[i][1] - pc);
		if (d > bestDist)
		{
			bestDist = d;
			best = i;
		}
	}
	npcSetIndex(best);

	int next = (best + 1) % npcPathCount; //face the next tile
	npcDR = npcPath[next][0] - npcPath[best][0];
	npcDC = npcPath[next][1] - npcPath[best][1];
}

//would the box at x,y be inside a wall, furniture or off the map?
bool tileBlocked(int x, int y)
{
	if (x < 0 || y < 0)
	{
		return true;
	}
	int c0 = x / tileSize, c1 = (x + boxSize - 1) / tileSize;
	int r0 = y / tileSize, r1 = (y + boxSize - 1) / tileSize;
	for (int r = r0; r <= r1; r++)
	{
		for (int c = c0; c <= c1; c++)
		{
			if (r >= rowCount || c >= colCount)
			{
				return true;
			}
			if (room[r][c] != floorTile && room[r][c] != doorTile)
			{
				return true;
			}
		}
	}
	return false;
}

HDC sceneDC = NULL;
HBITMAP sceneBmp = NULL;
HDC goggleDC = NULL; //saved scene with the green tint from goggles
HBITMAP goggleBmp = NULL;
unsigned int* gogglePix = NULL;
HDC alarmDC = NULL;
HBITMAP alarmBmp = NULL;
unsigned int* alarmPix = NULL;

//makes the hidden pictures we paint from: normal, goggle and alarm
void initScene()
{
	HWND console = GetConsoleWindow();
	HDC dc = GetDC(console);
	sceneDC = CreateCompatibleDC(dc);
	sceneBmp = CreateCompatibleBitmap(dc, colCount * tileSize, rowCount * tileSize);
	SelectObject(sceneDC, sceneBmp);

	//this took so much out of us to figure out
	BITMAPINFO bi = {};
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = colCount * tileSize;
	bi.bmiHeader.biHeight = -(rowCount * tileSize);
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	goggleDC = CreateCompatibleDC(dc);
	goggleBmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&gogglePix, NULL, 0);
	SelectObject(goggleDC, goggleBmp);
	alarmDC = CreateCompatibleDC(dc);
	alarmBmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&alarmPix, NULL, 0);
	SelectObject(alarmDC, alarmBmp);
	ReleaseDC(console, dc);
}

//saved picture that matches the screen
HDC activeScene()
{
	if (alarmRed) return alarmDC;
	return gogglesOn ? goggleDC : sceneDC;
}

//takes a photo of the room before anyone walks on it
void saveScene()
{
	HWND console = GetConsoleWindow();
	HDC dc = GetDC(console);
	BitBlt(sceneDC, 0, 0, colCount * tileSize, rowCount * tileSize, dc, 0, 0, SRCCOPY);
	ReleaseDC(console, dc);
}

//rebuild the green tinted scene
void makeGoggleScene()
{
	int w = colCount * tileSize, h = rowCount * tileSize;
	BitBlt(goggleDC, 0, 0, w, h, sceneDC, 0, 0, SRCCOPY);
	GdiFlush();
	for (int i = 0; i < w * h; i++)
	{
		unsigned int p = gogglePix[i];
		COLORREF t = greenTint(RGB((p >> 16) & 255, (p >> 8) & 255, p & 255));
		gogglePix[i] = ((unsigned int)GetRValue(t) << 16) | ((unsigned int)GetGValue(t) << 8) | GetBValue(t);
	}
}

//red copy of the normal scene
void makeAlarmScene()
{
	int w = colCount * tileSize, h = rowCount * tileSize;
	BitBlt(alarmDC, 0, 0, w, h, sceneDC, 0, 0, SRCCOPY);
	GdiFlush();
	for (int i = 0; i < w * h; i++)
	{
		unsigned int p = alarmPix[i];
		COLORREF t = redTint(RGB((p >> 16) & 255, (p >> 8) & 255, p & 255));
		alarmPix[i] = ((unsigned int)GetRValue(t) << 16) | ((unsigned int)GetGValue(t) << 8) | GetBValue(t);
	}
}

//paint the saved picture
void paintScene(HDC src)
{
	HWND console = GetConsoleWindow();
	HDC dc = GetDC(console);
	ExcludeClipRect(dc, screenWidth - 275, 0, screenWidth - 15, tileSize);
	ExcludeClipRect(dc, goggleX1 - 2, 2, goggleX2 + 3, tileSize - 1);
	ExcludeClipRect(dc, menuHintX1 - 2, 2, menuHintX2 + 3, tileSize - 1); //keep the menu hint
	BitBlt(dc, 0, 0, colCount * tileSize, rowCount * tileSize, src, 0, 0, SRCCOPY);
	ReleaseDC(console, dc);
}

//all the moving and erasing and all
void eraseDetective(int x, int y)
{
	HWND console = GetConsoleWindow();
	HDC dc = GetDC(console);
	ExcludeClipRect(dc, screenWidth - 275, 0, screenWidth - 15, tileSize); //skip the status panel
	ExcludeClipRect(dc, goggleX1 - 2, 2, goggleX2 + 3, tileSize - 1); //skip the goggle panel
	BitBlt(dc, x, y, boxSize, boxSize, activeScene(), x, y, SRCCOPY);
	ReleaseDC(console, dc);
}

bool promptShown = false;

const int promptX1 = 345, promptX2 = 645;
//the gold box telling you to press E
void drawPrompt(const char* msg = "PRESS E TO INSPECT")
{
	COLORREF panel = RGB(36, 31, 38);
	COLORREF gold = RGB(255, 215, 0);
	int x1 = promptX1, y1 = 4, x2 = promptX2, y2 = tileSize - 4;
	myRect(x1, y1, x2, y2, gold, panel);
	drawText(x1 + 20, y1 + (y2 - y1 - 22) / 2, 22, msg, gold, panel);
	promptShown = true;
}

//makes the gold box go away
void hidePrompt()
{
	HWND console = GetConsoleWindow();
	HDC dc = GetDC(console);
	BitBlt(dc, promptX1 - 2, 0, promptX2 - promptX1 + 5, tileSize, activeScene(), promptX1 - 2, 0, SRCCOPY);
	ReleaseDC(console, dc);
	promptShown = false;
}

//old message from back when one clue ended the game. unused now
void drawFoundMessage()
{
	char msg[] = "EVIDENCE FOUND - GAME STOPPED (ESC TO EXIT)";
	COLORREF panel = RGB(36, 31, 38);
	COLORREF green = RGB(60, 170, 90);
	int x1 = 20, y1 = 4, x2 = x1 + 620, y2 = tileSize - 4;
	myRect(x1, y1, x2, y2, green, panel);
	drawText(x1 + 20, y1 + (y2 - y1 - 22) / 2, 22, msg, green, panel);
}

void waitForKey(); //might seem random but i promise it's defined down there somewhere
//just keep going

//is the player in a shadow?
bool playerHidden(int px, int py)
{
	int pr = (py + boxSize / 2) / tileSize, pc = (px + boxSize / 2) / tileSize;
	for (int i = 0; i < shadowCount; i++)
	{
		if (shadows[i][0] != currentRoom) continue;
		if (pr >= shadows[i][1] && pr < shadows[i][1] + shadows[i][3] &&
			pc >= shadows[i][2] && pc < shadows[i][2] + shadows[i][4]) return true;
	}
	return false;
}

//oh no...
bool npcSeesPlayer(int px, int py)
{
	if (npcRoom != currentRoom || playerHidden(px, py)) return false;
	int nr = npcY / tileSize, nc = npcX / tileSize;
	int pr = (py + boxSize / 2) / tileSize, pc = (px + boxSize / 2) / tileSize;

	int dr = 0, dc = 0;
	if (pr == nr && pc != nc) dc = (pc > nc) ? 1 : -1;
	else if (pc == nc && pr != nr) dr = (pr > nr) ? 1 : -1;
	else return false;

	if (dr != npcDR || dc != npcDC) return false; //not facing the player
	int dist = abs(pr - nr) + abs(pc - nc);
	if (dist > viewRange) return false;

	for (int i = 1; i < dist; i++) { //anything in between?
		int r = nr + dr * i, c = nc + dc * i;
		if (room[r][c] != floorTile && room[r][c] != doorTile) return false;
	}
	return true;
}

//shortest walk to the player and get him >:)
bool bfsStep(int fromR, int fromC, int toR, int toC, int& stepR, int& stepC)
{
	int dist[rowCount][maxColCount];
	int qr[rowCount * maxColCount], qc[rowCount * maxColCount];
	int head = 0, tail = 0;
	int dr[4] = { -1, 1, 0, 0 }, dc[4] = { 0, 0, -1, 1 };

	for (int r = 0; r < rowCount; r++)
		for (int c = 0; c < colCount; c++)
			dist[r][c] = -1;

	dist[toR][toC] = 0;
	qr[tail] = toR; qc[tail] = toC; tail++;
	while (head < tail) {
		int r = qr[head], c = qc[head]; head++;
		for (int k = 0; k < 4; k++) {
			int nr = r + dr[k], nc = c + dc[k];
			if (nr < 0 || nr >= rowCount || nc < 0 || nc >= colCount) continue;
			if (dist[nr][nc] != -1 || room[nr][nc] != floorTile) continue;
			dist[nr][nc] = dist[r][c] + 1;
			qr[tail] = nr; qc[tail] = nc; tail++;
		}
	}

	if (dist[fromR][fromC] == -1) return false;
	for (int k = 0; k < 4; k++) {
		int r = fromR + dr[k], c = fromC + dc[k];
		if (r < 0 || r >= rowCount || c < 0 || c >= colCount) continue;
		if (dist[r][c] != -1 && dist[r][c] < dist[fromR][fromC]) {
			stepR = r; stepC = c;
			return true;
		}
	}
	return false;
}

//visible only while chasing or with goggles on
bool npcShouldShow()
{
	return npcRoom == currentRoom && (npcState == 1 || gogglesOn);
}

//draw or erase the npc to match
void syncNPC()
{
	bool want = npcShouldShow();
	if (want && !npcDrawn)
	{
		drawNPC(npcX, npcY);
		npcDrawn = true;
	}
	else if (!want && npcDrawn)
	{
		eraseDetective(npcX, npcY);
		npcDrawn = false;
	}
}

//move the npc and update the way it' faces it's looking
void npcMoveTo(int r, int c)
{
	npcDR = r - npcY / tileSize;
	npcDC = c - npcX / tileSize;
	if (npcDrawn) eraseDetective(npcX, npcY);
	npcY = r * tileSize;
	npcX = c * tileSize;
	npcDrawn = false;
	syncNPC();
}

//are you close enough for him to notice? shadows save you
bool npcNoticesPlayer(int px, int py)
{
	if (npcRoom != currentRoom || playerHidden(px, py)) return false;
	int dr = abs(npcY / tileSize - (py + boxSize / 2) / tileSize);
	int dc = abs(npcX / tileSize - (px + boxSize / 2) / tileSize);
	return dr <= noticeRange && dc <= noticeRange;
}

//one npc step
void updateNPC(int px, int py)
{
	if (npcRoom != currentRoom) return; //no npc in this room

	int nr = npcY / tileSize, nc = npcX / tileSize;
	int pr = (py + boxSize / 2) / tileSize, pc = (px + boxSize / 2) / tileSize;

	//notices you when you are close enough
	if (npcState != 1 && (npcNoticesPlayer(px, py) || (gogglesOn && npcSeesPlayer(px, py)))) npcState = 1;
	else if (npcState == 1 && playerHidden(px, py)) npcState = 2;

	if (npcState == 0) {
		int next = (npcIndex + 1) % npcPathCount;
		int r = npcPath[next][0], c = npcPath[next][1];
		if (pr == r && pc == c) return; //player in the way
		npcIndex = next;
		npcMoveTo(r, c);
	}
	else {
		int tr = pr, tc = pc; //chase
		if (npcState == 2) { //go back to the path
			tr = npcPath[npcIndex][0];
			tc = npcPath[npcIndex][1];
			if (nr == tr && nc == tc) { npcState = 0; return; }
		}
		int stepR, stepC;
		if (bfsStep(nr, nc, tr, tc, stepR, stepC) && !(stepR == pr && stepC == pc))
			npcMoveTo(stepR, stepC);
	}
}

//you're cooked lowkey
//runs when the npc is in the detective's personal space
bool npcCaughtPlayer(int px, int py)
{
	if (npcRoom != currentRoom || npcState != 1 || playerHidden(px, py)) return false;
	int dr = abs(npcY / tileSize - (py + boxSize / 2) / tileSize);
	int dc = abs(npcX / tileSize - (px + boxSize / 2) / tileSize);
	return dr + dc <= 1;
}

//which door is on this tile? -1 means none
int findDoor(int r, int c)
{
	for (int i = 0; i < doorCount; i++)
	{
		if (doors[i][0] == currentRoom && doors[i][1] == r && doors[i][2] == c)
		{
			return i;
		}
	}
	return -1;
}

//fresh room straight out the oven
void drawRoom()
{
	gogglesOn = false;
	npcDrawn = false;
	alarmOn = false;
	alarmRed = false;
	buildShell(currentRoom);
	drawScene();
	drawAllEvidence();
	saveScene();
	drawGoggleHUD();
}

//G pressed
void startGoggles(int px, int py)
{
	alarmRed = false;
	goggleUsesLeft[currentRoom]--;
	gogglesOn = true;
	gogglesStart = GetTickCount64();
	gogglesBarLast = gogglesStart;
	makeGoggleScene();
	paintScene(goggleDC);
	promptShown = false;
	drawDetective(px, py);
	npcDrawn = false;
	syncNPC();
	drawGoggleHUD();
}

//time up, back to normal
void stopGoggles(int px, int py)
{
	alarmRed = false;
	gogglesOn = false;
	paintScene(sceneDC);
	promptShown = false;
	drawDetective(px, py);
	npcDrawn = false;
	syncNPC();
	drawGoggleHUD();
}

//counts down the goggles and keeps the bar moving
void updateGoggles(int px, int py)
{
	if (!gogglesOn) return;
	ULONGLONG now = GetTickCount64();
	if (now - gogglesStart >= goggleMs)
	{
		stopGoggles(px, py);
	}
	else if (now - gogglesBarLast >= 100)
	{
		gogglesBarLast = now;
		drawGoggleBar();
	}
}

//uses reset in every room
void resetGoggles()
{
	for (int i = 0; i < roomCount; i++)
	{
		goggleUsesLeft[i] = goggleUseCount;
	}
}

//switch the whole room to the red or the normal half of the blink to create panic
void setAlarmPhase(bool red, int px, int py)
{
	alarmRed = red;
	paintScene(red ? alarmDC : activeScene());
	promptShown = false;
	drawDetective(px, py);
	npcDrawn = false;
	syncNPC();
}

//failed a puzzle. an alarm goes off, then the room starts blinking red
void startAlarm(int px, int py)
{
	makeAlarmScene();
	Beep(300, 200); //the buzzer
	Beep(200, 300);
	alarmOn = true;
	alarmStart = GetTickCount64();
	alarmLast = alarmStart;
	setAlarmPhase(true, px, py);
}

//shush
void stopAlarm(int px, int py)
{
	alarmOn = false;
	if (alarmRed) setAlarmPhase(false, px, py);
}

//called every frame
void updateAlarm(int px, int py)
{
	if (!alarmOn) return;
	ULONGLONG now = GetTickCount64();
	if (now - alarmStart >= alarmMs || npcState != 1)
	{
		stopAlarm(px, py); //time is up, or he lost you... hopefully
	}
	else if (now - alarmLast >= alarmBlinkMs)
	{
		alarmLast = now;
		setAlarmPhase(!alarmRed, px, py);
	}
}

//through the door we go
void changeRoom(int d, int& px, int& py)
{
	currentRoom = doors[d][3];
	py = doors[d][4] * tileSize + (tileSize - boxSize);
	px = doors[d][5] * tileSize + (tileSize - boxSize);
	spawnNPC(currentRoom, px, py);
	drawRoom();
	drawDetective(px, py);
	syncNPC();
	promptShown = false;

	if (currentRoom == bedroom && !tipGoggleShown) //first time inside the house
	{
		tipGoggleShown = true;
		goggleTutorial(px, py);
	}
}
//duel scene!!
double gK = 1.0;
int gOX = 0;
//gx and gy turn comic coordinates into real screen pixels
int gx(int v) { return gOX + (int)(v * gK); }
int gy(int v) { return (int)(v * gK); }

//mixes two colours, t out of total of the way from a to b
COLORREF cMix(COLORREF a, COLORREF b, int t, int total)
{
	if (total < 1) return a;
	int r = GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t / total;
	int g = GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t / total;
	int bl = GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t / total;
	return RGB(r, g, bl);
}

//myRect but in comic coordinates
void cRect(int x1, int y1, int x2, int y2, COLORREF border, COLORREF fill)
{
	int a = gx(x1), b = gy(y1), c = gx(x2), d = gy(y2);
	if (a > c) { int t = a; a = c; c = t; }
	if (b > d) { int t = b; b = d; d = t; }
	myRect(a, b, c, d, border, fill);
}

//myEllipse but in comic coordinates
void cOval(int x1, int y1, int x2, int y2, COLORREF border, COLORREF fill)
{
	int a = gx(x1), b = gy(y1), c = gx(x2), d = gy(y2);
	if (a > c) { int t = a; a = c; c = t; }
	if (b > d) { int t = b; b = d; d = t; }
	myEllipse(a, b, c, d, border, fill);
}

//a slightly thicker line
void cEdge(int x1, int y1, int x2, int y2, COLORREF col)
{
	myLine(gx(x1), gy(y1), gx(x2), gy(y2), col);
	myLine(gx(x1), gy(y1) + 1, gx(x2), gy(y2) + 1, col);
}

//filled polygon. making it here to make my life easier
void cPoly(int cx, int f, const int pts[][2], int pointCount, COLORREF edge, COLORREF fill)
{
	POINT p[16];
	if (pointCount > 16) pointCount = 16;
	for (int i = 0; i < pointCount; i++)
	{
		p[i].x = gx(cx + f * pts[i][0]);
		p[i].y = gy(pts[i][1]);
	}
	HWND console = GetConsoleWindow();
	HDC dc = GetDC(console);
	HPEN pen = CreatePen(PS_SOLID, 1, edge);
	HBRUSH brush = CreateSolidBrush(fill);
	HGDIOBJ oldPen = SelectObject(dc, pen);
	HGDIOBJ oldBrush = SelectObject(dc, brush);
	Polygon(dc, p, pointCount);
	SelectObject(dc, oldPen);
	SelectObject(dc, oldBrush);
	DeleteObject(pen);
	DeleteObject(brush);
	ReleaseDC(console, dc);
}

//vertical gradient
void cGrad(int x1, int y1, int x2, int y2, COLORREF top, COLORREF bottom)
{
	int steps = (y2 - y1) / 3;
	if (steps < 1) steps = 1;
	for (int i = 0; i < steps; i++)
	{
		int a = y1 + (y2 - y1) * i / steps;
		int b = y1 + (y2 - y1) * (i + 1) / steps + 1;
		COLORREF c = cMix(top, bottom, i, steps - 1);
		cRect(x1, a, x2, b, c, c);
	}
}

//soft light
void cGlow(int cx, int cy, int r, COLORREF inner, COLORREF outer)
{
	for (int i = 10; i >= 0; i--)
	{
		COLORREF c = cMix(inner, outer, i, 10);
		int rr = r * (i + 1) / 11;
		cOval(cx - rr, cy - rr, cx + rr, cy + rr, c, c);
	}
}

//head with rim light
void cHead(int cx, int f, int x1, int y1, int x2, int y2, COLORREF rim, COLORREF skin, COLORREF ink)
{
	cOval(cx + f * x1, y1, cx + f * x2, y2, rim, skin);
	cOval(cx + f * (x1 - 4), y1, cx + f * (x2 - 4), y2, ink, ink);
}

//specks floating around for the mood
void cDust(int count, COLORREF col)
{
	for (int i = 0; i < count; i++)
	{
		int x = 40 + (i * 173 + 61) % 720;
		int y = 50 + (i * 97 + 43) % 400;
		cRect(x, y, x + 2, y + 2, col, col);
	}
}

//bars with a caption in each one
void cBars(char* top, char* bottom)
{
	COLORREF ink = RGB(4, 4, 6), txt = RGB(200, 175, 120);
	int sz = (int)(18 * gK);
	cRect(screenWidth / 2, 0, 800, 36, ink, ink);
	cRect(screenWidth / 2, 464, 800, 500, ink, ink);
	drawText(gx(screenWidth / 4), gy(9), sz, top, txt, ink);
	drawText(gx(screenWidth / 4), gy(473), sz, bottom, txt, ink);
}

//short pause so you don't skip by accident, then waits for any key
void waitForKey()
{
	Sleep(700);
	FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
	while (CheckKeyPressed(100) == 0) {}
}

//blacks out the screen and sets up the 800x500 drawing space
void beginComic()
{
	gK = screenHeight / 500.0;
	gOX = (screenWidth - (int)(800 * gK)) / 2;
	myRect(0, 0, screenWidth, screenHeight, RGB(4, 4, 6), RGB(4, 4, 6));
}

//scene 1. cinema.
void showSightedScene()
{
	char top[] = "CASE FILE 07";
	char bottom[] = "THE SUSPECT";
	COLORREF ink = RGB(12, 12, 16), rim = RGB(150, 98, 58);
	beginComic();

	static const int ceiling[][2] = { {0,36},{800,36},{520,110},{280,110} };
	static const int leftWall[][2] = { {0,36},{280,110},{280,300},{0,464} };
	static const int rightWall[][2] = { {800,36},{520,110},{520,300},{800,464} };
	static const int floorP[][2] = { {0,464},{280,300},{520,300},{800,464} };
	cPoly(0, 1, ceiling, 4, RGB(10, 10, 14), RGB(12, 12, 16));
	cPoly(0, 1, leftWall, 4, RGB(20, 21, 27), RGB(22, 24, 30));
	cPoly(0, 1, rightWall, 4, RGB(20, 21, 27), RGB(22, 24, 30));
	cPoly(0, 1, floorP, 4, RGB(20, 18, 20), RGB(24, 21, 23));
	cRect(280, 110, 520, 300, RGB(14, 14, 18), RGB(16, 16, 20));

	for (int x = 70; x <= 210; x += 70)
	{
		int t = 36 + 74 * x / 280, b = 464 - 164 * x / 280;
		cEdge(x, t, x, b, RGB(32, 34, 42));
		cEdge(800 - x, t, 800 - x, b, RGB(32, 34, 42));
	}
	cEdge(0, 336, 280, 243, RGB(40, 42, 52));
	cEdge(800, 336, 520, 243, RGB(40, 42, 52));
	cGlow(120, 182, 30, RGB(255, 205, 140), RGB(26, 26, 30));
	cGlow(210, 179, 24, RGB(255, 205, 140), RGB(26, 26, 30));
	cGlow(680, 182, 30, RGB(255, 205, 140), RGB(26, 26, 30));
	cGlow(590, 179, 24, RGB(255, 205, 140), RGB(26, 26, 30));

	cGlow(400, 215, 120, RGB(150, 100, 60), RGB(30, 28, 30));
	cGrad(362, 128, 438, 300, RGB(255, 228, 175), RGB(200, 120, 60));

	static const int spill[][2] = { {362,300},{438,300},{600,464},{200,464} };
	cPoly(0, 1, spill, 4, RGB(60, 40, 28), RGB(66, 44, 30));
	for (int xb = 0; xb <= 800; xb += 100) cEdge(400, 300, xb, 464, RGB(30, 26, 28));
	for (int k = 1; k <= 5; k++)
	{
		int y = 300 + 164 * k * k / 36;
		int dx = (y - 300) * 280 / 164;
		cEdge(280 - dx, y, 520 + dx, y, RGB(30, 26, 28));
	}
	static const int shadow[][2] = { {391,300},{409,300},{436,464},{364,464} };
	cPoly(0, 1, shadow, 4, RGB(14, 11, 11), RGB(14, 11, 11));

	//tall black figure
	COLORREF eInk = RGB(4, 4, 6), eRim = RGB(46, 32, 22);
	static const int eBody[][2] = { {384,176},{416,176},{422,190},{420,250},{414,300},{404,300},{402,262},{398,262},{396,300},{386,300},{380,250},{378,190} };
	cOval(391, 148, 409, 170, eRim, eInk);
	cRect(396, 168, 404, 178, eInk, eInk);
	cPoly(0, 1, eBody, 12, eRim, eInk);
	cRect(395, 157, 397, 159, RGB(190, 40, 40), RGB(190, 40, 40)); //eyes
	cRect(403, 157, 405, 159, RGB(190, 40, 40), RGB(190, 40, 40));

	//detective from behind
	static const int coat[][2] = { {46,464},{58,280},{96,230},{140,208},{196,208},{244,230},{282,282},{292,464} };
	static const int arm[][2] = { {252,236},{284,284},{300,410},{272,418},{262,330} };
	static const int collarL[][2] = { {126,214},{142,208},{150,236},{132,244} };
	static const int collarR[][2] = { {214,214},{198,208},{190,236},{208,244} };
	static const int crown[][2] = { {140,96},{200,96},{206,134},{134,134} };
	static const int band[][2] = { {134,122},{206,122},{206,134},{134,134} };
	cPoly(0, 1, coat, 8, ink, RGB(16, 17, 22));
	cEdge(120, 230, 110, 464, RGB(26, 28, 36));
	cEdge(170, 230, 172, 464, RGB(26, 28, 36));
	cEdge(220, 236, 236, 464, RGB(26, 28, 36));
	cPoly(0, 1, arm, 5, RGB(10, 10, 14), RGB(20, 22, 28));
	cOval(266, 404, 300, 440, rim, RGB(58, 42, 34)); //hand hovering near the holster
	cRect(146, 196, 190, 216, ink, RGB(12, 12, 16)); //neck
	cPoly(0, 1, collarL, 4, ink, RGB(30, 32, 40));
	cPoly(0, 1, collarR, 4, ink, RGB(30, 32, 40));
	cHead(0, 1, 142, 132, 204, 200, rim, RGB(110, 76, 58), RGB(12, 12, 16));
	cOval(98, 126, 242, 148, rim, RGB(10, 10, 14)); //hat brim
	cPoly(0, 1, crown, 4, ink, RGB(16, 16, 20));
	cPoly(0, 1, band, 4, ink, RGB(36, 30, 28));
	cEdge(200, 96, 206, 134, rim);
	cEdge(196, 208, 244, 230, rim);
	cEdge(244, 230, 282, 282, rim);
	cEdge(282, 282, 292, 464, rim);

	cDust(36, RGB(150, 120, 90));
	cBars(top, bottom);
}

//the guy with the gun. entity decides if it's the suspect version
void cShooter(int cx, int f, bool entity)
{
	COLORREF ink = RGB(6, 5, 8), edge = RGB(40, 26, 18), rim = RGB(255, 176, 96);
	static const int shadow[][2] = { {-30,444},{30,444},{70,464},{-60,464} };
	static const int legBack[][2] = { {-30,392},{-6,392},{-26,444},{-48,444} };
	static const int legFront[][2] = { {-2,392},{24,392},{54,444},{30,444} };
	static const int armD[][2] = { {18,242},{100,262},{102,280},{22,270} };
	static const int armE[][2] = { {22,232},{100,262},{102,280},{22,262} };
	static const int slide[][2] = { {104,260},{166,260},{166,274},{104,274} };
	static const int sight[][2] = { {158,255},{166,255},{166,260},{158,260} };
	static const int grip[][2] = { {106,274},{124,274},{116,302},{100,302} };

	cPoly(cx, f, shadow, 4, RGB(10, 7, 8), RGB(10, 7, 8));
	cPoly(cx, f, legBack, 4, edge, ink);
	cPoly(cx, f, legFront, 4, edge, ink);

	if (!entity)
	{
		static const int coat[][2] = { {-16,236},{18,236},{34,250},{36,300},{52,392},{-46,392},{-38,300},{-32,250} };
		static const int flap[][2] = { {-36,296},{-78,340},{-66,398},{-46,392} };
		static const int crown[][2] = { {-18,152},{16,152},{18,172},{-20,172} };
		static const int nose[][2] = { {19,196},{27,206},{19,210} };
		cPoly(cx, f, flap, 4, edge, ink);
		cPoly(cx, f, coat, 8, edge, ink);
		cPoly(cx, f, armD, 4, edge, ink);
		cRect(cx - f * 10, 218, cx + f * 12, 240, ink, ink); //neck
		cHead(cx, f, -17, 172, 19, 224, rim, RGB(120, 78, 52), ink);
		cPoly(cx, f, nose, 3, rim, RGB(120, 78, 52));
		cOval(cx - f * 40, 166, cx + f * 44, 180, edge, ink); //hat brim
		cPoly(cx, f, crown, 4, edge, ink);
		cEdge(cx + f * 16, 152, cx + f * 18, 172, rim);
		cEdge(cx + f * 18, 236, cx + f * 34, 250, rim);
		cEdge(cx + f * 34, 250, cx + f * 36, 300, rim);
		cEdge(cx + f * 36, 300, cx + f * 52, 392, rim);
	}
	else
	{
		static const int suit[][2] = { {-18,212},{18,212},{36,228},{34,300},{30,400},{-34,400},{-36,300},{-34,228} };
		cPoly(cx, f, suit, 8, edge, ink);
		cPoly(cx, f, armE, 4, edge, ink);
		cRect(cx - f * 9, 194, cx + f * 9, 216, ink, ink); //neck
		cHead(cx, f, -16, 148, 16, 200, rim, RGB(120, 78, 52), ink);
		cRect(cx + f * 8, 166, cx + f * 11, 168, RGB(190, 40, 40), RGB(190, 40, 40)); //eye glint
		cEdge(cx + f * 22, 232, cx + f * 36, 228, rim);
		cEdge(cx + f * 36, 228, cx + f * 34, 300, rim);
		cEdge(cx + f * 34, 300, cx + f * 30, 400, rim);
	}

	//gun and hand
	cPoly(cx, f, slide, 4, RGB(60, 60, 64), RGB(8, 8, 10));
	cPoly(cx, f, sight, 4, RGB(60, 60, 64), RGB(8, 8, 10));
	cPoly(cx, f, grip, 4, RGB(60, 60, 64), RGB(8, 8, 10));
	cOval(cx + f * 96, 262, cx + f * 122, 290, edge, RGB(40, 28, 24));
	cEdge(cx + f * 108, 261, cx + f * 162, 261, RGB(235, 205, 160)); //metal glint
	cEdge(cx + f * 18, 242, cx + f * 100, 262, rim); //arm rim light
}

//scene 2. even more cinema.
void showStandoffScene()
{
	char top[] = "CASE FILE 07";
	char bottom[] = "NEITHER MOVES";
	beginComic();

	cRect(0, 36, 800, 464, RGB(10, 9, 11), RGB(12, 10, 12));
	cGlow(400, 200, 240, RGB(120, 70, 40), RGB(14, 11, 12));

	//window
	cGrad(230, 70, 570, 330, RGB(255, 232, 180), RGB(190, 100, 50));
	COLORREF bar = RGB(10, 8, 10);
	cRect(224, 64, 576, 70, bar, bar);
	cRect(224, 330, 576, 336, bar, bar);
	cRect(224, 64, 230, 336, bar, bar);
	cRect(570, 64, 576, 336, bar, bar);
	cRect(313, 70, 319, 330, bar, bar);
	cRect(397, 70, 403, 330, bar, bar);
	cRect(481, 70, 487, 330, bar, bar);
	cRect(230, 148, 570, 154, bar, bar);
	cRect(230, 238, 570, 244, bar, bar);
	cGrad(0, 336, 800, 464, RGB(44, 30, 22), RGB(6, 5, 6));
	static const int shaft[][2] = { {230,336},{570,336},{700,464},{100,464} };
	cPoly(0, 1, shaft, 4, RGB(64, 42, 28), RGB(64, 42, 28));
	static const int s1[][2] = { {312,336},{318,336},{256,464},{244,464} };
	static const int s2[][2] = { {397,336},{403,336},{406,464},{394,464} };
	static const int s3[][2] = { {482,336},{488,336},{556,464},{544,464} };
	cPoly(0, 1, s1, 4, RGB(24, 16, 14), RGB(24, 16, 14));
	cPoly(0, 1, s2, 4, RGB(24, 16, 14), RGB(24, 16, 14));
	cPoly(0, 1, s3, 4, RGB(24, 16, 14), RGB(24, 16, 14));
	cEdge(0, 362, 800, 362, RGB(24, 18, 16));
	cEdge(0, 396, 800, 396, RGB(20, 15, 14));
	cEdge(0, 434, 800, 434, RGB(16, 12, 12));
	cShooter(170, 1, false);
	cShooter(630, -1, true);

	COLORREF flare = RGB(255, 236, 200);
	cEdge(322, 267, 350, 267, flare);
	cEdge(336, 253, 336, 281, flare);
	cEdge(450, 267, 478, 267, flare);
	cEdge(464, 253, 464, 281, flare);
	cDust(44, RGB(190, 140, 90));
	cBars(top, bottom);
}

//duel scene

const int duelKey = VK_SPACE; //shoot key
const int duelFeet = 420;
const int duelPlayerX = 170, duelSuspectX = 630;
const COLORREF duelSky = RGB(196, 96, 56);
const COLORREF duelSun = RGB(244, 176, 92);
const COLORREF duelGround = RGB(96, 54, 40);
const COLORREF duelLine = RGB(76, 42, 32);

//banner with big text about the duel
void duelText(const char* s, int ht, COLORREF col)
{
	char buf[80] = {};
	int len = 0;
	while (s[len] && len < 79)
	{
		buf[len] = s[len];
		len++;
	}
	COLORREF panel = RGB(22, 10, 10);
	cRect(180, 50, 620, 180, RGB(255, 215, 0), panel);
	drawText(gx(400) - textWidth((int)(ht * gK), buf) / 2, gy(62), (int)(ht * gK), buf, col, panel);
}

//silhouette, f = 1 faces right, pose 0 gun down, 1 raised, 2 fallen
void duelFigure(int cx, int f, COLORREF col, int pose)
{
	if (pose == 2)
	{
		cRect(cx - 45, 396, cx + 45, 420, col, col); //body lying down
		cOval(cx - f * 62 - 16, 396, cx - f * 62 + 16, 424, col, col); //head, away from the opponent
		cRect(cx + f * 45, 402, cx + f * 100, 418, col, col); //legs
		cOval(cx - f * 98 - 22, 412, cx - f * 98 + 22, 424, col, col); //hat, knocked off
		return;
	}
	cRect(cx - 18, 338, cx - 3, duelFeet, col, col); //legs
	cRect(cx + 3, 338, cx + 18, duelFeet, col, col);
	cRect(cx - 26, 262, cx + 26, 342, col, col); //coat
	cRect(cx - 9, 250, cx + 9, 266, col, col); //neck
	cOval(cx - 17, 222, cx + 17, 258, col, col); //head
	cOval(cx - 36, 216, cx + 36, 230, col, col); //hat brim
	cRect(cx - 17, 190, cx + 17, 222, col, col); //hat crown
	if (pose == 0)
	{
		cRect(cx + f * 22, 270, cx + f * 36, 340, col, col); //arm hanging
	}
	else
	{
		cRect(cx + f * 10, 280, cx + f * 78, 294, col, col); //arm out
		cRect(cx + f * 70, 268, cx + f * 106, 286, col, col); //gun
		cRect(cx + f * 72, 286, cx + f * 84, 306, col, col); //grip
	}
}

//redraw the whole scene
void drawDuel(int playerPose, int suspectPose)
{
	const char* you = "DETECTIVE INSHAL";
	const char* him = (currentRoom == basement) ? "TAHA TAHIR" : "SUSPECT"; //in the dungeon he has a name
	int sz = (int)(20 * gK);

	cRect(0, 36, 800, 300, duelSky, duelSky);
	cOval(330, 230, 470, 370, duelSun, duelSun); //sun, lower half hidden by the ground
	cRect(0, 300, 800, 464, duelGround, duelGround);
	cEdge(0, 340, 800, 340, duelLine);
	cEdge(0, 380, 800, 380, duelLine);
	cEdge(0, 430, 800, 430, duelLine);

	duelFigure(duelPlayerX, 1, RGB(14, 18, 30), playerPose);
	duelFigure(duelSuspectX, -1, RGB(30, 8, 10), suspectPose);

	drawText(gx(duelPlayerX) - textWidth(sz, you) / 2, gy(423), sz, you, RGB(235, 205, 160), duelGround);
	drawText(gx(duelSuspectX) - textWidth(sz, him) / 2, gy(423), sz, him, RGB(235, 205, 160), duelGround);
}

//winner fires, loser falls
void duelShot(bool playerWins)
{
	int f = playerWins ? 1 : -1; //shooter direction
	int sx = playerWins ? duelPlayerX : duelSuspectX; //shooter x
	int tx = playerWins ? duelSuspectX : duelPlayerX; //target x
	int mx = sx + f * 106, my = 277; //gun tip
	int hx = tx - f * 26, hy = 300; //hit point

	drawDuel(playerWins ? 1 : 0, playerWins ? 0 : 1);
	cEdge(mx, my, hx, hy, RGB(255, 240, 170)); //bullet trail
	cOval(mx + f * 14 - 26, my - 26, mx + f * 14 + 26, my + 26, RGB(255, 150, 30), RGB(255, 200, 70));
	cOval(mx + f * 14 - 12, my - 12, mx + f * 14 + 12, my + 12, RGB(255, 240, 170), RGB(255, 250, 220));
	cOval(hx - 9, hy - 9, hx + 9, hy + 9, RGB(90, 0, 0), RGB(200, 20, 20));
	Beep(180, 90);
	Sleep(350);
	drawDuel(playerWins ? 1 : 2, playerWins ? 2 : 1); //loser falls, winner keeps aiming
}

//duel: shoot with space after FIRE, before the suspect does. pressing early loses
//reactMin and reactMax in ms, lower is harder
//returns true if the detective wins
bool duelCombat(int reactMin = 350, int reactMax = 650)
{
	char top[] = "CASE FILE 07";
	char bottom[] = "THE DUEL";
	if (reactMax < reactMin) reactMax = reactMin;

	beginComic();
	cBars(top, bottom);
	drawDuel(0, 0);

	if (!tipDuelShown) //the first duel explains the controls
	{
		tipDuelShown = true;
		duelTip();
		beginComic();
		cBars(top, bottom);
		drawDuel(0, 0);
	}

	while (GetAsyncKeyState(duelKey) & 0x8000) Sleep(10); //wait until the key is released
	Sleep(600);

	bool early = false;
	const char* digits[] = { "3", "2", "1" };
	for (int i = 0; i < 3 && !early; i++)
	{
		duelText(digits[i], 90, RGB(240, 225, 190));
		Beep(500, 50);
		for (int t = 0; t < 650 && !early; t += 5)
		{
			Sleep(5);
			if (GetAsyncKeyState(duelKey) & 0x8000) early = true;
		}
	}

	bool playerWins = false;
	if (early)
	{
		duelText("TOO EARLY!", 70, RGB(255, 190, 60));
		Beep(200, 200);
		Sleep(700);
	}
	else
	{
		int suspectTime = reactMin + rand() % (reactMax - reactMin + 1);
		ULONGLONG t0 = GetTickCount64();
		duelText("FIRE!", 90, RGB(255, 70, 50));
		Beep(900, 60);
		while (true)
		{
			ULONGLONG elapsed = GetTickCount64() - t0;
			if (elapsed >= (ULONGLONG)suspectTime) break; //suspect fires first
			if (GetAsyncKeyState(duelKey) & 0x8000)
			{
				playerWins = true;
				break;
			}
			Sleep(2);
		}
	}

	duelShot(playerWins);
	if (playerWins) duelText("DETECTIVE INSHAL WINS", 30, RGB(90, 220, 120));
	else            duelText("DETECTIVE INSHAL LOSES", 30, RGB(240, 70, 60));
	waitForKey();
	return playerWins;
}

//evidence puzzles

const int puzzleLose = 0, puzzleWin = 1, puzzleQuit = 2;
const bool puzzleAlertNpc = true; //true = failing a puzzle makes the suspect run at the detective
const int alertMinDistance = 6; //he never starts closer than this many tiles, so there is time to hide
const COLORREF puzzleBg = RGB(4, 4, 6), puzzlePanel = RGB(36, 31, 38);
const COLORREF puzzleGold = RGB(255, 215, 0), puzzleLight = RGB(234, 221, 202);
const COLORREF puzzleGreen = RGB(60, 220, 110), puzzleRed = RGB(230, 60, 50);

//text centred on cx, in the 800x500 space
void pzText(int cx, int y, int size, const char* s, COLORREF col, COLORREF bg = puzzleBg)
{
	int pixels = (int)(size * gK);
	drawText(gx(cx) - textWidth(pixels, s) / 2, gy(y), pixels, s, col, bg);
}

//waits for a key, returns its code or 0
int pzKey(DWORD waitMs)
{
	HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
	ULONGLONG t0 = GetTickCount64();
	do
	{
		DWORD n = 0;
		GetNumberOfConsoleInputEvents(in, &n);
		while (n > 0)
		{
			INPUT_RECORD rec;
			DWORD got = 0;
			ReadConsoleInput(in, &rec, 1, &got);
			n--;
			if (rec.EventType == KEY_EVENT && rec.Event.KeyEvent.bKeyDown)
				return rec.Event.KeyEvent.wVirtualKeyCode;
		}
		Sleep(10);
	} while (GetTickCount64() - t0 < waitMs);
	return 0;
}

//waits until keys are released, then clears the queue
void pzRelease()
{
	int keys[] = { 'E', VK_SPACE, VK_ESCAPE, VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN };
	for (int i = 0; i < 7; i++)
	{
		while (GetAsyncKeyState(keys[i]) & 0x8000) Sleep(10);
	}
	FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
}

//every puzzle starts the same way: title on top, controls at the bottom
void pzBegin(const char* title, const char* help)
{
	beginComic();
	pzText(400, 8, 28, title, puzzleGold);
	pzText(400, 448, 18, help, puzzleLight);
	pzRelease();
}

const ULONGLONG puzzleMs = 30000; //30 seconds per puzzle

//time bar and seconds left
void pzTimeBar(ULONGLONG left, ULONGLONG total)
{
	int w = (int)(600 * left / total);
	COLORREF col = (left < 5000) ? puzzleRed : puzzleGreen;
	cRect(100, 478, 700, 490, puzzlePanel, puzzlePanel);
	if (w > 0) cRect(100, 478, 100 + w, 490, col, col);
	char secs[] = "TIME 00";
	int s = (int)((left + 999) / 1000);
	secs[5] = '0' + (s / 10) % 10;
	secs[6] = '0' + s % 10;
	cRect(710, 470, 798, 496, puzzleBg, puzzleBg);
	pzText(754, 474, 18, secs, col, puzzleBg);
}

//solved or failed, then hands back the result
int pzEnd(bool win)
{
	cRect(200, 190, 600, 290, win ? puzzleGreen : puzzleRed, puzzlePanel);
	pzText(400, 205, 40, win ? "SOLVED" : "FAILED", win ? puzzleGreen : puzzleRed, puzzlePanel);
	pzText(400, 258, 18, "PRESS ANY KEY", puzzleLight, puzzlePanel);
	Beep(win ? 900 : 200, 250);
	waitForKey();
	return win ? puzzleWin : puzzleLose;
}

//puzzle 1: combination lock
void drawDials(const int guess[3], int sel)
{
	for (int i = 0; i < 3; i++)
	{
		int x = 310 + i * 90;
		char d[2] = { (char)('0' + guess[i]), 0 };
		cRect(x - 35, 60, x + 35, 140, (i == sel) ? puzzleGold : RGB(90, 85, 95), puzzlePanel);
		pzText(x, 75, 46, d, puzzleLight, puzzlePanel);
	}
}

//guess the code in 6 tries before time runs out
int puzzleLock()
{
	const int TRIES = 6;
	const int secret[3] = { 1, 5, 6 };
	//the words for every mix of right positions (1st adds 1, 2nd adds 2, 3rd adds 4)
	const char* results[8] = { "NONE", "1ST", "2ND", "1ST AND 2ND",
							   "3RD", "1ST AND 3RD", "2ND AND 3RD", "ALL THREE" };
	int guess[3] = { 2, 2, 2 }, sel = 0, used = 0;
	pzBegin("SINK LOCKBOX", "LEFT/RIGHT: BOX   UP/DOWN: NUMBER   SPACE: TRY   ESC: LEAVE");
	pzText(400, 150, 18, "FIND THE 3 DIGIT CODE. EACH DIGIT IS FROM 1 TO 6.", puzzleLight);
	pzText(400, 180, 20, "TRIES LEFT: 6", puzzleGold);
	pzText(230, 214, 16, "TRY", puzzleLight);
	pzText(340, 214, 16, "YOUR CODE", puzzleLight);
	pzText(540, 214, 16, "RIGHT POSITIONS", puzzleLight);
	drawDials(guess, sel);
	ULONGLONG t0 = GetTickCount64(), lastBar = 0;
	pzTimeBar(puzzleMs, puzzleMs);
	while (true)
	{
		ULONGLONG e = GetTickCount64() - t0;
		if (e >= puzzleMs) return pzEnd(false); //time is up
		if (e - lastBar >= 200)
		{
			lastBar = e;
			pzTimeBar(puzzleMs - e, puzzleMs);
		}
		int k = pzKey(30);
		if (k == 0) continue;
		if (k == VK_ESCAPE) return puzzleQuit;
		if (k == VK_LEFT) sel = (sel + 2) % 3;
		if (k == VK_RIGHT) sel = (sel + 1) % 3;
		if (k == VK_UP) guess[sel] = guess[sel] % 6 + 1;
		if (k == VK_DOWN) guess[sel] = (guess[sel] + 4) % 6 + 1;
		drawDials(guess, sel);
		if (k == VK_SPACE)
		{
			int mask = 0;
			for (int i = 0; i < 3; i++)
			{
				if (guess[i] == secret[i]) mask += 1 << i;
			}
			int y = 242 + used * 32;
			COLORREF col = (mask == 7) ? puzzleGreen : puzzleGold;
			char number[] = "0";
			number[0] = '1' + used;
			char code[] = "0  0  0";
			for (int i = 0; i < 3; i++) code[i * 3] = '0' + guess[i];
			pzText(230, y, 20, number, col);
			pzText(340, y, 20, code, col);
			pzText(540, y, 20, results[mask], col);
			used++;
			char left[] = "TRIES LEFT: 0";
			left[12] = '0' + (TRIES - used);
			cRect(300, 178, 500, 208, puzzleBg, puzzleBg);
			pzText(400, 180, 20, left, puzzleGold);
			Beep(600, 60);
			if (mask == 7 || used == TRIES)
			{
				Sleep(1200);
				return pzEnd(mask == 7);
			}
		}
	}
}

//puzzle 2: signal lamp
//lamps: up, right, down, left
void drawLampSignal(int i, bool lit)
{
	int x[4] = { 400, 520, 400, 280 };
	int y[4] = { 130, 240, 350, 240 };
	COLORREF on[4] = { RGB(255, 70, 60), RGB(70, 150, 255), RGB(70, 240, 110), RGB(255, 225, 60) };
	COLORREF off[4] = { RGB(90, 25, 22), RGB(22, 45, 90), RGB(20, 80, 38), RGB(90, 75, 15) };
	cOval(x[i] - 50, y[i] - 50, x[i] + 50, y[i] + 50, puzzleLight, lit ? on[i] : off[i]);
}

//light up, beep, switch off
void flashLamp(int i, int ms)
{
	int tone[4] = { 784, 659, 523, 392 };
	drawLampSignal(i, true);
	Beep(tone[i], ms);
	drawLampSignal(i, false);
}

//swaps the text above the lamps
void lampMessage(const char* s)
{
	cRect(150, 48, 650, 76, puzzleBg, puzzleBg);
	pzText(400, 50, 22, s, puzzleLight);
}

//copy the flashes. 3, then 4, then 5. one slip and you're done
int puzzleSignal()
{
	int seq[5];
	for (int i = 0; i < 5; i++) seq[i] = rand() % 4;
	pzBegin("SIGNAL LAMP", "REPEAT THE FLASHES WITH THE ARROW KEYS   ESC: LEAVE");
	for (int i = 0; i < 4; i++) drawLampSignal(i, false);
	//the clock only runs on the player's turn
	ULONGLONG usedMs = 0, lastBar = 0;
	pzTimeBar(puzzleMs, puzzleMs);
	for (int len = 3; len <= 5; len++)
	{
		lampMessage("WATCH...");
		Sleep(900);
		for (int i = 0; i < len; i++)
		{
			flashLamp(seq[i], 400);
			Sleep(200);
		}
		FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE)); //ignore keys pressed while watching
		lampMessage("YOUR TURN");
		int step = 0;
		ULONGLONG turnStart = GetTickCount64();
		while (step < len)
		{
			ULONGLONG e = usedMs + (GetTickCount64() - turnStart);
			if (e >= puzzleMs) return pzEnd(false);
			if (e - lastBar >= 200)
			{
				lastBar = e;
				pzTimeBar(puzzleMs - e, puzzleMs);
			}
			int k = pzKey(50);
			if (k == VK_ESCAPE) return puzzleQuit;
			int lamp = -1;
			if (k == VK_UP) lamp = 0;
			if (k == VK_RIGHT) lamp = 1;
			if (k == VK_DOWN) lamp = 2;
			if (k == VK_LEFT) lamp = 3;
			if (lamp == -1) continue;
			flashLamp(lamp, 180);
			if (lamp != seq[step]) return pzEnd(false);
			step++;
		}
		usedMs += GetTickCount64() - turnStart;
		Sleep(400);
	}
	return pzEnd(true);
}

//puzzle 3: fingerprint match
//gap: side of the break (0 top, 1 right, 2 bottom, 3 left)
//scar: 0 rising, 1 falling
void drawPrint(int cx, int cy, int gap, int scar)
{
	COLORREF paper = RGB(225, 210, 180), ink = RGB(50, 35, 40);
	cRect(cx - 70, cy - 85, cx + 70, cy + 85, paper, paper);
	for (int k = 0; k < 6; k++)
	{
		int rx = 60 - k * 10, ry = 78 - k * 13;
		cOval(cx - rx, cy - ry, cx + rx, cy + ry, ink, ink);
		cOval(cx - rx + 5, cy - ry + 5, cx + rx - 5, cy + ry - 5, paper, paper);
	}
	int rx = 50, ry = 65; //the break is in the second ridge
	if (gap == 0) cRect(cx - 12, cy - ry - 2, cx + 12, cy - ry + 7, paper, paper);
	if (gap == 1) cRect(cx + rx - 7, cy - 14, cx + rx + 2, cy + 14, paper, paper);
	if (gap == 2) cRect(cx - 12, cy + ry - 7, cx + 12, cy + ry + 2, paper, paper);
	if (gap == 3) cRect(cx - rx - 2, cy - 14, cx - rx + 7, cy + 14, paper, paper);
	int d = (scar == 0) ? -1 : 1;
	for (int t = -2; t <= 2; t++)
		cEdge(cx - 32, cy - 32 * d + t, cx + 32, cy + 32 * d + t, paper);
}

//gold bar under whichever print you're pointing at
void drawPrintMarker(int sel)
{
	for (int i = 0; i < 4; i++)
	{
		int x = 130 + i * 180;
		COLORREF col = (i == sel) ? puzzleGold : puzzleBg;
		cRect(x - 70, 424, x + 70, 434, col, col);
	}
}

//four prints, only one is the real match. choose wisely
int puzzleFingerprint()
{
	const ULONGLONG limit = puzzleMs;
	int gap = rand() % 4, scar = rand() % 2;
	//first one is the match, the others differ in one thing
	int opt[4][2] = { {gap, scar}, {gap, 1 - scar}, {(gap + 1) % 4, scar}, {(gap + 2) % 4, scar} };
	int order[4] = { 0, 1, 2, 3 };
	for (int i = 3; i > 0; i--) //shuffle
	{
		int j = rand() % (i + 1);
		int t = order[i]; order[i] = order[j]; order[j] = t;
	}
	pzBegin("FINGERPRINT MATCH", "LEFT/RIGHT: CHOOSE   SPACE: CONFIRM   ESC: LEAVE");
	pzText(180, 120, 20, "FOUND AT THE SCENE", puzzleLight);
	drawPrint(400, 135, gap, scar);
	for (int i = 0; i < 4; i++)
		drawPrint(130 + i * 180, 332, opt[order[i]][0], opt[order[i]][1]);
	int sel = 0;
	drawPrintMarker(sel);
	ULONGLONG t0 = GetTickCount64(), lastBar = 0;
	pzTimeBar(limit, limit);
	while (true)
	{
		ULONGLONG e = GetTickCount64() - t0;
		if (e >= limit) return pzEnd(false);
		if (e - lastBar >= 200)
		{
			lastBar = e;
			pzTimeBar(limit - e, limit);
		}
		int k = pzKey(30);
		if (k == VK_ESCAPE) return puzzleQuit;
		if (k == VK_LEFT) { sel = (sel + 3) % 4; drawPrintMarker(sel); }
		if (k == VK_RIGHT) { sel = (sel + 1) % 4; drawPrintMarker(sel); }
		if (k == VK_SPACE) return pzEnd(order[sel] == 0);
	}
}

//puzzle 4: coded note
//moves capital letters forward by shift
void shiftText(const char* text, char* out, int shift)
{
	int i = 0;
	for (; text[i]; i++)
	{
		char c = text[i];
		if (c >= 'A' && c <= 'Z') c = (char)('A' + (c - 'A' + shift) % 26);
		out[i] = c;
	}
	out[i] = 0;
}

//shows the note at the current shift and how many mistakes you have left
void drawNote(const char* coded, int turn, int wrongCount)
{
	char shown[40];
	shiftText(coded, shown, (26 - turn) % 26);
	COLORREF paper = RGB(225, 210, 180);
	cRect(120, 150, 680, 270, RGB(120, 90, 50), paper);
	pzText(400, 193, 30, shown, RGB(40, 25, 20), paper);
	char info[] = "SHIFT: 00     WRONG TRIES LEFT: 0";
	info[7] = '0' + turn / 10;
	info[8] = '0' + turn % 10;
	info[32] = '0' + (3 - wrongCount);
	cRect(150, 300, 650, 330, puzzleBg, puzzleBg);
	pzText(400, 302, 22, info, puzzleGold);
}

//slide the letters until the note makes sense
int puzzleCipher()
{
	const ULONGLONG limit = puzzleMs;
	const char* notes[4] = { "ONLY ONE SPARE KEY", "I DO NOT TRUST HIM",
							 "SOMEONE WATCHES ME", "HE KNOWS MY HABITS" };
	int shift = rand() % 21 + 3; //3 to 23
	char coded[40];
	shiftText(notes[rand() % 4], coded, shift);
	int turn = 0, wrongCount = 0;
	pzBegin("CODED NOTE", "LEFT/RIGHT: SHIFT LETTERS   SPACE: SUBMIT   ESC: LEAVE");
	pzText(400, 90, 20, "SHIFT THE LETTERS UNTIL THE NOTE MAKES SENSE", puzzleLight);
	drawNote(coded, turn, wrongCount);
	ULONGLONG t0 = GetTickCount64(), lastBar = 0;
	pzTimeBar(limit, limit);
	while (true)
	{
		ULONGLONG e = GetTickCount64() - t0;
		if (e >= limit) return pzEnd(false);
		if (e - lastBar >= 200)
		{
			lastBar = e;
			pzTimeBar(limit - e, limit);
		}
		int k = pzKey(30);
		if (k == VK_ESCAPE) return puzzleQuit;
		if (k == VK_LEFT) { turn = (turn + 25) % 26; drawNote(coded, turn, wrongCount); }
		if (k == VK_RIGHT) { turn = (turn + 1) % 26; drawNote(coded, turn, wrongCount); }
		if (k == VK_SPACE)
		{
			if (turn == shift) return pzEnd(true);
			wrongCount++;
			Beep(200, 150);
			if (wrongCount == 3) return pzEnd(false);
			drawNote(coded, turn, wrongCount);
		}
	}
}

//what happens when E is pressed on evidence
//one puzzle per evidence entry
//the evidence tells the story in the order it is found, so the name only comes out at the end
const char* clueName[evidenceCount] = {
	"A SMASHED POCKET WATCH",
	"A TORN LETTER",
	"A GLASS WITH FINGERPRINTS",
	"A NOTE AND A SPARE KEY"
};
//the last line of each one is what Detective Inshal thinks
const char* clueLines[evidenceCount][3] = {
	{ "The glass is cracked and the hands stopped at 1:56 AM.",
	  "Sir Kamran was killed at that minute.",
	  "DETECTIVE INSHAL: THE MURDER HAPPENED AT 1:56 AM." },
	{ "Sir Kamran wrote that rent money kept going missing.",
	  "He suspected someone in the building and planned to act.",
	  "DETECTIVE INSHAL: SOMEONE HAD A REASON TO SILENCE HIM." },
	{ "A bitter drink with laudanum in it was left behind.",
	  "The fingerprints on the glass are not Sir Kamran's.",
	  "DETECTIVE INSHAL: A SUSPECT WAS IN THE ROOM THAT NIGHT." },
	{ "Taha Tahir, the caretaker, holds the only spare key.",
	  "Nobody else could enter apartment 404 at 1:56 AM.",
	  "DETECTIVE INSHAL: IT WAS TAHA TAHIR. I AM SURE NOW." }
};

//a small picture for each clue, centred on cx, cy
void drawClueIcon(int n, int cx, int cy)
{
	COLORREF dark = RGB(40, 30, 20), paper = RGB(240, 232, 205);
	if (n == 0)
	{
		cOval(cx - 36, cy - 36, cx + 36, cy + 36, RGB(120, 90, 20), RGB(232, 226, 200));
		cEdge(cx, cy, cx + 14, cy - 8, dark); //1:56
		cEdge(cx, cy, cx - 11, cy - 24, dark);
		cEdge(cx - 12, cy - 32, cx + 20, cy + 26, RGB(120, 120, 130)); //crack
	}
	else if (n == 1)
	{
		cRect(cx - 46, cy - 30, cx + 46, cy + 30, RGB(120, 100, 70), paper);
		for (int i = 0; i < 4; i++) cEdge(cx - 36, cy - 18 + i * 12, cx - 8, cy - 18 + i * 12, RGB(120, 100, 80));
		cEdge(cx + 6, cy - 30, cx + 18, cy, dark); //torn edge
		cEdge(cx + 18, cy, cx + 6, cy + 30, dark);
	}
	else if (n == 2)
	{
		cRect(cx - 20, cy - 38, cx + 20, cy + 30, RGB(120, 150, 165), RGB(190, 220, 235));
		cRect(cx - 17, cy - 4, cx + 17, cy + 28, RGB(70, 40, 20), RGB(120, 70, 30));
		cOval(cx + 36, cy - 12, cx + 60, cy + 20, RGB(90, 80, 70), RGB(180, 170, 150)); //fingerprint
	}
	else
	{
		cOval(cx - 40, cy - 16, cx - 8, cy + 16, RGB(120, 90, 20), RGB(200, 165, 60));
		cRect(cx - 8, cy - 4, cx + 44, cy + 4, RGB(120, 90, 20), RGB(200, 165, 60));
		cRect(cx + 28, cy + 4, cx + 34, cy + 16, RGB(120, 90, 20), RGB(200, 165, 60));
		cRect(cx + 38, cy + 4, cx + 44, cy + 14, RGB(120, 90, 20), RGB(200, 165, 60));
	}
}

//puzzleCounter has already gone up, so it is the number of this clue
void showEvidenceScreen()
{
	int n = puzzleCounter - 1;
	char title[] = "EVIDENCE 0 OF 4";
	title[9] = '0' + puzzleCounter;
	pzRelease();
	beginComic();
	cRect(30, 30, 770, 470, puzzleGold, puzzlePanel);
	pzText(400, 44, 34, title, puzzleGold, puzzlePanel);
	drawClueIcon(n, 400, 128);
	pzText(400, 190, 28, clueName[n], puzzleLight, puzzlePanel);
	pzText(400, 236, 20, clueLines[n][0], puzzleLight, puzzlePanel);
	pzText(400, 268, 20, clueLines[n][1], puzzleLight, puzzlePanel);
	pzText(400, 332, 20, clueLines[n][2], puzzleGold, puzzlePanel);
	pzText(400, 436, 16, "PRESS ANY KEY TO CONTINUE", RGB(150, 145, 155), puzzlePanel);
	waitForKey();
}

//matches each clue to its puzzle
int runPuzzle(int ev)
{
	if (ev == 0) return puzzleLock(); //kitchen sink
	if (ev == 1) return puzzleSignal(); //bedroom side table
	if (ev == 2) return puzzleFingerprint(); //dining room
	return puzzleCipher(); //study desk
}

//secret screen: the top right corner of the outside area
const int secretRow = 2; //first walkable row
//the column is colCount - 2, the last walkable column before the right wall

//one blood splotch: a blob, a few satellite drops and a drip running down
void bloodSplat(int cx, int cy, int r)
{
	COLORREF blood = RGB(180, 10, 10);
	myEllipse(cx - r, cy - r, cx + r, cy + r, blood, blood);

	for (int i = 0; i < 6; i++) //satellite drops
	{
		int ox = rand() % (r * 3) - r * 3 / 2;
		int oy = rand() % (r * 3) - r * 3 / 2;
		int sr = r / 5 + rand() % (r / 3 + 1) + 2;
		myEllipse(cx + ox - sr, cy + oy - sr, cx + ox + sr, cy + oy + sr, blood, blood);
	}

	int dx = cx + rand() % r - r / 2; //drip
	int dw = r / 5 + 2;
	int len = r + rand() % (r * 2);
	myRect(dx - dw, cy, dx + dw, cy + len, blood, blood);
	myEllipse(dx - dw, cy + len - dw, dx + dw, cy + len + dw, blood, blood);
}

//you found it. should not have looked
void showSecretScreen(int px, int py)
{
	HWND console = GetConsoleWindow();
	RECT r;
	GetClientRect(console, &r);
	int w = r.right, h = r.bottom; //the whole terminal

	const char* lines[3] = { "TAHA TAHIR", "WHAT ARE YOU", "DOING HERE" };
	COLORREF bg = RGB(0, 0, 0), fg = RGB(255, 255, 255);

	//biggest font where the widest line still fits on screen
	int size = h / 4;
	while (size > 10)
	{
		int widest = 0;
		for (int i = 0; i < 3; i++)
		{
			int tw = textWidth(size, lines[i]);
			if (tw > widest) widest = tw;
		}
		if (widest <= w * 9 / 10) break;
		size -= 4;
	}

	pzRelease(); //let go of the arrow keys first
	myRect(0, 0, w, h, bg, bg);

	int lineH = size * 12 / 10;
	int y = (h - lineH * 3) / 2;
	for (int i = 0; i < 3; i++)
	{
		drawText((w - textWidth(size, lines[i])) / 2, y + i * lineH, size, lines[i], fg, bg);
	}

	//blood goes on top of the text
	int base = h / 14;
	for (int i = 0; i < 14; i++) //all over the screen
	{
		bloodSplat(rand() % w, rand() % h, base / 2 + rand() % base);
	}
	for (int i = 0; i < 3; i++) //a few on the text itself
	{
		int tw = textWidth(size, lines[i]);
		int x = (w - tw) / 2 + rand() % tw;
		bloodSplat(x, y + i * lineH + rand() % lineH, base / 2 + rand() % base);
	}

	while (pzKey(50) != VK_ESCAPE) {} //only ESC closes it
	pzRelease();

	//back to the game
	myRect(0, 0, w, h, backgroundColor1, backgroundColor1); //margin
	drawRoom();
	drawDetective(px, py);
	syncNPC();
	drawStatus(playerHidden(px, py));
	promptShown = false;
	npcLast = GetTickCount64();
}

//true once every clue is collected
bool allEvidenceFound()
{
	for (int i = 0; i < evidenceCount; i++)
	{
		if (evidence[i][3] == 0) return false;
	}
	return true;
}

//failed a puzzle: the suspect heard it and runs at the detective. hide in a shadow and he loses you
void alertNPC(int px, int py)
{
	if (npcRoom != currentRoom || npcPathCount == 0) return; //no npc in this room
	int pr = (py + boxSize / 2) / tileSize, pc = (px + boxSize / 2) / tileSize;
	int nr = npcY / tileSize, nc = npcX / tileSize;
	if (abs(nr - pr) + abs(nc - pc) < alertMinDistance)
	{
		//too close to be fair, so start him on the path tile farthest from the detective
		int best = 0, bestDist = -1;
		for (int i = 0; i < npcPathCount; i++)
		{
			int d = abs(npcPath[i][0] - pr) + abs(npcPath[i][1] - pc);
			if (d > bestDist)
			{
				bestDist = d;
				best = i;
			}
		}
		npcSetIndex(best);
	}
	npcState = 1; //chase
}

//runs the puzzle and deals with winning, losing or backing out
void handleEvidence(int ev, int& px, int& py, bool& running)
{
	int result = runPuzzle(ev);
	pzRelease();
	if (result == puzzleWin)
	{
		evidence[ev][3] = 1; //mark as collected
		puzzleCounter++; //one more distinct puzzle solved
		showEvidenceScreen();
		if (puzzleCounter >= puzzlesNeeded)
		{
			beginComic();
			pzText(400, 160, 50, "ALL CLUES FOUND", puzzleGold);
			pzText(400, 215, 22, "ALL FOUR POINT TO TAHA TAHIR.", puzzleLight);
			pzText(400, 250, 22, "SOMETHING IS WRONG WITH THE BED...", puzzleLight);
			pzText(400, 290, 22, "GO BACK TO THE BEDROOM AND INSPECT IT.", puzzleLight);
			waitForKey();
		}
	}
	else if (result == puzzleLose && puzzleAlertNpc)
	{
		alertNPC(px, py); //stay where you are, he is coming
	}
	pzRelease();
	drawRoom();
	drawDetective(px, py);
	syncNPC();
	drawStatus(playerHidden(px, py));
	promptShown = false;
	npcLast = GetTickCount64();
	if (result == puzzleLose && puzzleAlertNpc && npcState == 1) startAlarm(px, py); //buzzer and red blink
}

//he got you. coin flip between a duel and getting caught outright
void caughtScenario(int& px, int& py) {

	bool won = false; //true if the detective wins
	int duelOrCaught = rand() % 100 + 1;
	if (duelOrCaught <= 50) {
		showSightedScene();
		waitForKey();
		showStandoffScene();
		waitForKey();
		won = duelCombat();
	}
	else {
		char msg[] = "CAUGHT.";
		myRect(0, 0, screenWidth, screenHeight, RGB(20, 0, 0), RGB(20, 0, 0));
		drawText(screenWidth / 2 - 100, screenHeight / 2 - 30, 60, msg, RGB(214, 48, 48), RGB(20, 0, 0));
		Sleep(700);
		FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
		while (CheckKeyPressed(100) == 0) {} //wait for any key
	}

	resetGoggles(); //uses come back

	if (won) {
		//won: stay here, the suspect shows up far away
		spawnNPC(currentRoom, px, py);
		drawRoom();
		drawDetective(px, py);
		syncNPC();
		drawStatus(playerHidden(px, py));
		promptShown = false;
		npcLast = GetTickCount64();
		return;
	}

	//lost: back to the room in resetTo
	int caughtIn = currentRoom;
	currentRoom = resetTo[caughtIn][0];
	py = resetTo[caughtIn][1] * tileSize;
	px = resetTo[caughtIn][2] * tileSize;
	spawnNPC(currentRoom, px, py);
	drawRoom();
	drawDetective(px, py);
	syncNPC();
	drawStatus(playerHidden(px, py));
	promptShown = false;
	npcLast = GetTickCount64();

}

//banishes the blinking cursor to the corner
void hideCursor()
{
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 1;
	info.bVisible = FALSE;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
	CONSOLE_SCREEN_BUFFER_INFO screen;
	if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &screen))
	{
		COORD away;
		away.X = screen.dwSize.X - 1;
		away.Y = screen.dwSize.Y - 1;
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), away);
	}
}

//next to the bed, once enough puzzles are solved
bool nearBed(int px, int py)
{
	if (currentRoom != bedroom || puzzleCounter < puzzlesNeeded || bossDefeated) return false;
	int row = (py + boxSize / 2) / tileSize;
	int col = (px + boxSize / 2) / tileSize;
	for (int r = row - 1; r <= row + 1; r++)
	{
		for (int c = col - 1; c <= col + 1; c++)
		{
			if (r >= 0 && r < rowCount && c >= 0 && c < colCount && room[r][c] == bedTile) return true;
		}
	}
	return false;
}

//ending: pressing ESC in the basement shows a three panel comic, then the game goes back to the menu
bool backToMenu = false; //set when the ending was shown, main goes back to the menu
bool gameStarted = false; //true while a game is running, the menu then says CONTINUE instead of START
bool showMenu(); //defined further down

//M: back to the menu without ending the game, CONTINUE comes back to the same spot
void pauseToMenu(int px, int py, bool& running)
{
	if (!showMenu())
	{
		running = false; //quit from the menu
		return;
	}
	drawRoom();
	drawDetective(px, py);
	syncNPC();
	drawStatus(playerHidden(px, py));
	promptShown = false;
	npcLast = GetTickCount64();
	pzRelease();
}

//each panel fills the screen, one after the other
const int panelWidth = 760, panelHeight = 360;

//gold frame around a comic panel
void drawFrame(int ox, int oy)
{
	cRect(ox - 4, oy - 4, ox + panelWidth + 4, oy + panelHeight + 4, puzzleGold, puzzleBg);
}

//small "1 / 3" tab in the corner of a panel
void drawTab(int ox, int oy, const char* text)
{
	cRect(ox + 14, oy + 12, ox + 84, oy + 38, puzzleGold, puzzlePanel);
	pzText(ox + 49, oy + 15, 16, text, puzzleGold, puzzlePanel);
}

//a man in a coat and hat standing on the ground at (cx, feet), height is about 190
void drawDetectiveFigure(int cx, int feet)
{
	cOval(cx - 34, feet - 6, cx + 34, feet + 8, RGB(24, 24, 30), RGB(24, 24, 30));
	cRect(cx - 16, feet - 62, cx + 16, feet, RGB(20, 15, 10), RGB(50, 40, 30));
	cRect(cx - 24, feet - 142, cx + 24, feet - 56, RGB(60, 45, 30), RGB(110, 85, 55));
	cRect(cx - 4, feet - 142, cx + 4, feet - 80, RGB(60, 45, 30), RGB(80, 60, 40));
	cOval(cx - 14, feet - 172, cx + 14, feet - 140, RGB(60, 45, 30), RGB(235, 195, 160));
	cOval(cx - 30, feet - 172, cx + 30, feet - 158, RGB(40, 30, 20), RGB(90, 70, 45));
	cRect(cx - 17, feet - 194, cx + 17, feet - 170, RGB(40, 30, 20), RGB(90, 70, 45));
}

//panel 1: night street, the detective reaches for the car door
void drawCarPanel(int ox, int oy)
{
	drawFrame(ox, oy);
	cGrad(ox, oy, ox + panelWidth, oy + 290, RGB(10, 14, 34), RGB(52, 56, 96));
	cOval(ox + 620, oy + 30, ox + 680, oy + 90, RGB(220, 215, 170), RGB(240, 235, 200));
	for (int i = 0; i < 14; i++)
	{
		int sx = ox + 20 + i * 52 + (i % 3) * 11, sy = oy + 14 + (i * 37) % 90;
		cRect(sx, sy, sx + 2, sy + 2, RGB(230, 230, 200), RGB(230, 230, 200));
	}

	//buildings behind
	cRect(ox, oy + 110, ox + 210, oy + 290, RGB(10, 10, 18), RGB(18, 18, 30));
	cRect(ox + 210, oy + 170, ox + 330, oy + 290, RGB(12, 12, 22), RGB(22, 22, 36));
	for (int r = 0; r < 3; r++)
	{
		for (int c = 0; c < 3; c++)
		{
			COLORREF lit = ((r + c) % 2 == 0) ? RGB(240, 200, 90) : RGB(26, 26, 40);
			cRect(ox + 24 + c * 58, oy + 130 + r * 48, ox + 52 + c * 58, oy + 160 + r * 48, RGB(60, 50, 20), lit);
		}
	}
	cRect(ox + 238, oy + 196, ox + 264, oy + 226, RGB(60, 50, 20), RGB(240, 200, 90));

	//street lamp
	cGlow(ox + 250, oy + 120, 50, RGB(255, 230, 140), RGB(30, 34, 70));
	cRect(ox + 247, oy + 120, ox + 253, oy + 290, RGB(20, 20, 26), RGB(50, 50, 58));
	cOval(ox + 236, oy + 108, ox + 264, oy + 128, RGB(120, 100, 30), RGB(255, 240, 160));

	//road
	cRect(ox, oy + 290, ox + panelWidth, oy + panelHeight, RGB(30, 30, 36), RGB(40, 40, 46));
	cRect(ox, oy + 286, ox + panelWidth, oy + 294, RGB(70, 70, 78), RGB(70, 70, 78));
	for (int i = 0; i < 6; i++)
	{
		cRect(ox + 30 + i * 130, oy + 336, ox + 90 + i * 130, oy + 344, RGB(150, 150, 120), RGB(150, 150, 120));
	}

	//car, closed doors
	cGlow(ox + 716, oy + 222, 34, RGB(255, 240, 150), RGB(52, 56, 96));
	cRect(ox + 392, oy + 196, ox + 722, oy + 272, RGB(90, 10, 10), RGB(190, 30, 30));
	cRect(ox + 450, oy + 144, ox + 660, oy + 198, RGB(90, 10, 10), RGB(160, 22, 22));
	cRect(ox + 462, oy + 154, ox + 544, oy + 194, RGB(40, 60, 80), RGB(130, 180, 210));
	cRect(ox + 556, oy + 154, ox + 648, oy + 194, RGB(40, 60, 80), RGB(130, 180, 210));
	cEdge(ox + 452, oy + 198, ox + 452, oy + 270, RGB(90, 10, 10));
	cRect(ox + 420, oy + 210, ox + 442, oy + 218, RGB(60, 50, 40), RGB(210, 200, 170));
	cOval(ox + 704, oy + 208, ox + 724, oy + 232, RGB(120, 100, 20), RGB(255, 240, 150));
	cRect(ox + 714, oy + 246, ox + 726, oy + 270, RGB(60, 50, 40), RGB(190, 180, 160));
	cOval(ox + 420, oy + 248, ox + 476, oy + 304, RGB(10, 10, 10), RGB(70, 70, 76));
	cOval(ox + 640, oy + 248, ox + 696, oy + 304, RGB(10, 10, 10), RGB(70, 70, 76));
	cOval(ox + 438, oy + 266, ox + 458, oy + 286, RGB(40, 40, 46), RGB(150, 150, 158));
	cOval(ox + 658, oy + 266, ox + 678, oy + 286, RGB(40, 40, 46), RGB(150, 150, 158));

	//the detective, hand on the door handle
	int cx = ox + 340, feet = oy + 304;
	drawDetectiveFigure(cx, feet);
	cEdge(cx + 22, feet - 126, cx + 84, feet - 92, RGB(110, 85, 55));
	cEdge(cx + 22, feet - 125, cx + 84, feet - 91, RGB(110, 85, 55));
	drawTab(ox, oy, "1 / 3");
}

//panel 2: the police station at night
void drawStationPanel(int ox, int oy)
{
	drawFrame(ox, oy);
	cGrad(ox, oy, ox + panelWidth, oy + 300, RGB(14, 18, 40), RGB(40, 44, 78));
	cOval(ox + 660, oy + 34, ox + 710, oy + 84, RGB(220, 215, 170), RGB(240, 235, 200));
	for (int i = 0; i < 12; i++)
	{
		int sx = ox + 30 + i * 60 + (i % 3) * 9, sy = oy + 14 + (i * 41) % 60;
		cRect(sx, sy, sx + 2, sy + 2, RGB(230, 230, 200), RGB(230, 230, 200));
	}

	//the building
	cRect(ox + 150, oy + 60, ox + 610, oy + 84, RGB(30, 30, 38), RGB(76, 76, 88));
	cRect(ox + 170, oy + 84, ox + 590, oy + 300, RGB(30, 30, 38), RGB(56, 56, 66));
	cRect(ox + 270, oy + 96, ox + 490, oy + 144, puzzleGold, RGB(20, 30, 70));
	pzText(ox + 380, oy + 102, 34, "POLICE", puzzleGold, RGB(20, 30, 70));
	for (int i = 0; i < 2; i++)
	{
		cRect(ox + 196 + i * 66, oy + 176, ox + 246 + i * 66, oy + 236, RGB(40, 30, 10), RGB(240, 200, 90));
		cRect(ox + 448 + i * 66, oy + 176, ox + 498 + i * 66, oy + 236, RGB(40, 30, 10), RGB(240, 200, 90));
	}
	cRect(ox + 346, oy + 176, ox + 414, oy + 300, RGB(30, 20, 14), RGB(70, 45, 28));
	cRect(ox + 360, oy + 190, ox + 400, oy + 234, RGB(30, 20, 14), RGB(240, 200, 90));
	cGlow(ox + 330, oy + 160, 22, RGB(120, 170, 255), RGB(56, 56, 66));
	cGlow(ox + 430, oy + 160, 22, RGB(120, 170, 255), RGB(56, 56, 66));
	cOval(ox + 322, oy + 152, ox + 338, oy + 168, RGB(40, 60, 120), RGB(150, 200, 255));
	cOval(ox + 422, oy + 152, ox + 438, oy + 168, RGB(40, 60, 120), RGB(150, 200, 255));

	//street and steps
	cRect(ox, oy + 300, ox + panelWidth, oy + panelHeight, RGB(30, 30, 36), RGB(40, 40, 46));
	cRect(ox + 326, oy + 296, ox + 434, oy + 312, RGB(90, 90, 98), RGB(120, 120, 128));
	cRect(ox + 316, oy + 312, ox + 444, oy + 328, RGB(90, 90, 98), RGB(110, 110, 118));

	//the detective walks up with the case file
	drawDetectiveFigure(ox + 130, oy + 336);
	cRect(ox + 150, oy + 252, ox + 176, oy + 270, RGB(90, 70, 30), RGB(200, 170, 100));
	drawTab(ox, oy, "2 / 3");
}

//panel 3: Taha Tahir in his cell
void drawCellPanel(int ox, int oy)
{
	drawFrame(ox, oy);
	cRect(ox, oy, ox + panelWidth, oy + panelHeight, RGB(20, 19, 24), RGB(34, 31, 39));
	for (int i = 1; i < 8; i++)
	{
		cEdge(ox, oy + i * 45, ox + panelWidth, oy + i * 45, RGB(20, 19, 24));
	}
	cRect(ox + 540, oy + 40, ox + 640, oy + 130, RGB(10, 10, 14), RGB(36, 46, 90));
	cOval(ox + 572, oy + 56, ox + 608, oy + 92, RGB(200, 200, 170), RGB(240, 235, 200));
	cRect(ox, oy + 276, ox + panelWidth, oy + panelHeight, RGB(14, 13, 18), RGB(24, 23, 29));
	cGlow(ox + 300, oy + 110, 90, RGB(120, 90, 40), RGB(34, 31, 39));

	//bench and the prisoner with his head down
	cRect(ox + 170, oy + 232, ox + 430, oy + 254, RGB(40, 25, 12), RGB(100, 70, 40));
	cRect(ox + 190, oy + 254, ox + 204, oy + 290, RGB(40, 25, 12), RGB(80, 55, 30));
	cRect(ox + 396, oy + 254, ox + 410, oy + 290, RGB(40, 25, 12), RGB(80, 55, 30));
	int cx = ox + 300;
	cRect(cx - 34, oy + 150, cx + 34, oy + 236, RGB(10, 10, 12), RGB(210, 210, 214));
	for (int i = 0; i < 6; i++)
	{
		cRect(cx - 34, oy + 160 + i * 13, cx + 34, oy + 166 + i * 13, RGB(20, 20, 24), RGB(30, 30, 36));
	}
	cRect(cx - 34, oy + 236, cx + 56, oy + 262, RGB(10, 10, 12), RGB(50, 50, 56));
	cOval(cx - 18, oy + 106, cx + 18, oy + 152, RGB(60, 45, 30), RGB(215, 175, 140));
	cRect(cx - 20, oy + 98, cx + 20, oy + 116, RGB(10, 10, 12), RGB(30, 30, 36));
	cEdge(cx - 30, oy + 168, cx - 12, oy + 228, RGB(60, 60, 66));

	//bars in front
	for (int i = 0; i < 20; i++)
	{
		int bx = ox + 10 + i * 38;
		cRect(bx, oy, bx + 8, oy + panelHeight, RGB(20, 20, 24), RGB(110, 112, 120));
	}
	cRect(ox, oy + 72, ox + panelWidth, oy + 82, RGB(20, 20, 24), RGB(96, 98, 106));
	cRect(ox, oy + 270, ox + panelWidth, oy + 280, RGB(20, 20, 24), RGB(96, 98, 106));
	//name plate in front of the bars so it stays readable
	cRect(ox + 200, oy + 20, ox + 400, oy + 62, puzzleGold, RGB(40, 36, 30));
	pzText(ox + 300, oy + 28, 26, "TAHA TAHIR", puzzleGold, RGB(40, 36, 30));
	drawTab(ox, oy, "3 / 3");
}

//caption box under a panel
void drawCaption(int ox, int oy, const char* line1, const char* line2)
{
	int y = oy + panelHeight + 12;
	cRect(ox - 4, y, ox + panelWidth + 4, y + 72, puzzleGold, puzzlePanel);
	pzText(ox + panelWidth / 2, y + 8, 26, line1, puzzleGold, puzzlePanel);
	pzText(ox + panelWidth / 2, y + 42, 18, line2, puzzleLight, puzzlePanel);
}

//three panels and we can all go home
void showEnding()
{
	int ox = 20, oy = 16;
	pzRelease();
	beginComic();

	//each panel appears after a short wait (any key shows the next one sooner)
	drawCarPanel(ox, oy);
	drawCaption(ox, oy, "THE CASE IS SOLVED.", "DETECTIVE INSHAL GETS INTO HIS CAR.");
	pzKey(3500);
	drawStationPanel(ox, oy);
	drawCaption(ox, oy, "AT THE POLICE STATION", "HE HANDS IN THE CASE FILE.");
	pzKey(3500);
	drawCellPanel(ox, oy);
	drawCaption(ox, oy, "THE MURDERER IS BEHIND BARS.", "THE CASE IS CLOSED.");
	pzKey(2000);

	pzText(400, 476, 16, "PRESS ANY KEY TO RETURN TO THE MENU", RGB(150, 145, 155));
	waitForKey();
	pzRelease();
}

//---- the basement: the suspect walks up to you, talks, and then the final duel ----

//---- sound ----
//a tune is a list of notes {frequency in Hz, length in ms}, a frequency of 0 is a pause
//Beep waits until the note is over, so tunes only play when nothing else is happening
void playNotes(const int notes[][2], int count)
{
	for (int i = 0; i < count; i++)
	{
		if (notes[i][0] == 0) Sleep(notes[i][1]);
		else Beep(notes[i][0], notes[i][1]);
	}
}

//the boss theme: a low creeping line, one note for each step he takes, then it starts over
const int creepNotes[8] = { 147, 147, 175, 147, 131, 131, 165, 147 };
const int standoffTune[][2] = { {262, 300}, {0, 100}, {262, 300}, {0, 100}, {233, 700} }; //two bell tolls and a drop
const int hitTune[][2] = { {660, 70}, {880, 70}, {1100, 140} }; //you hit him, going up
const int hurtTune[][2] = { {300, 100}, {220, 100}, {150, 260} }; //he hit you, going down
const int winTune[][2] = { {523, 120}, {659, 120}, {784, 120}, {1047, 450} }; //do mi so do
const int loseTune[][2] = { {330, 250}, {311, 250}, {294, 250}, {220, 700} }; //sinking
const int sirenTune[][2] = { {800, 180}, {600, 180}, {800, 180}, {600, 180}, {800, 180}, {600, 180} };
const int engineTune[][2] = { {90, 90}, {0, 60}, {90, 90}, {0, 60}, {110, 120}, {140, 250} }; //the car starting

const DWORD bossStepMs = 280; //how slowly he walks towards you
const int bossLives = 3; //hits each side can take
const int bossRoundMax = 5; //most rounds possible (3 lives each)
const int bossReactMin[bossRoundMax] = { 440, 400, 360, 330, 300 }; //his reaction time in ms, round by round
const int bossReactMax[bossRoundMax] = { 640, 560, 500, 440, 380 }; //lower numbers are harder
int bossPlayerLives = bossLives, bossSuspectLives = bossLives;

//what he says before the duel, one box per line
const int bossLineCount = 2;
const char* bossLines[bossLineCount] = { "DETECTIVE INSHAL YOU CAN'T ESCAPE ME NOW.", "DRAW." };

//sets the 800x500 drawing space without clearing the screen
void setComicScale()
{
	gK = screenHeight / 500.0;
	gOX = (screenWidth - (int)(800 * gK)) / 2;
}

//types a line one letter at a time, centred on cx
//SPACE or ENTER shows the rest of the line at once
void typeText(int cx, int y, int size, const char* s, COLORREF col, COLORREF bg)
{
	int pixels = (int)(size * gK);
	int x = gx(cx) - textWidth(pixels, s) / 2; //where the whole line starts, so it stays still while typing
	char shown[120];
	int n = lstrlenA(s);
	if (n > 119) n = 119;
	for (int i = 1; i <= n; i++)
	{
		for (int k = 0; k < i; k++) shown[k] = s[k];
		shown[i] = 0;
		drawText(x, gy(y), pixels, shown, col, bg);
		char c = s[i - 1];
		if (c == ' ') continue;
		Sleep(34); //time between letters
		if (c == '.' || c == ',' || c == '!' || c == '?') Sleep(160); //a pause at punctuation
		if (GetAsyncKeyState(VK_SPACE) & 0x8000 || GetAsyncKeyState(VK_RETURN) & 0x8000)
		{
			drawText(x, gy(y), pixels, s, col, bg); //show the rest at once
			return;
		}
	}
}

//a dialogue box over whatever is on screen, in the colours of the menu
void showDialogue(const char* speaker, const char* line)
{
	setComicScale();
	cRect(60, 290, 740, 450, puzzleGold, puzzleBg);
	cRect(66, 296, 734, 444, puzzlePanel, puzzlePanel);
	drawText(gx(92), gy(308), (int)(22 * gK), speaker, puzzleGold, puzzlePanel);
	cRect(92, 342, 708, 344, puzzleGold, puzzleGold);
	while (GetAsyncKeyState(VK_SPACE) & 0x8000) Sleep(10); //a key from the last box would skip the typing
	typeText(400, 368, 26, line, puzzleLight, puzzlePanel);
	pzText(400, 418, 16, "PRESS ANY KEY", RGB(150, 145, 155), puzzlePanel);
	waitForKey();
}

//---- tips for new players ----

//one small box near the bottom of the screen, the pages of a tip are typed out inside it
//the height depends on the longest page, the bottom edge stays where it is
const int tipX1 = 200, tipX2 = 600, tipY2 = 458;
int tipY1 = 330;

//the empty tip box, taller when there are more lines
void drawTipFrame(const char* title, int maxLines)
{
	setComicScale();
	tipY1 = tipY2 - (74 + maxLines * 20);
	cRect(tipX1, tipY1, tipX2, tipY2, puzzleGold, puzzleBg);
	cRect(tipX1 + 4, tipY1 + 4, tipX2 - 4, tipY2 - 4, puzzlePanel, puzzlePanel);
	drawText(gx(tipX1 + 20), gy(tipY1 + 10), (int)(16 * gK), title, puzzleGold, puzzlePanel);
	cRect(tipX1 + 20, tipY1 + 34, tipX2 - 20, tipY1 + 35, puzzleGold, puzzleGold);
}

//one page of text in the box, then waits for waitKey (a key code like VK_SPACE or 'G')
void tipPage(const char* lines[], int lineCount, const char* footer, int waitKey)
{
	cRect(tipX1 + 8, tipY1 + 38, tipX2 - 8, tipY2 - 8, puzzlePanel, puzzlePanel); //clears the page before
	while (GetAsyncKeyState(VK_SPACE) & 0x8000) Sleep(10); //a key from the last page would skip the typing
	for (int i = 0; i < lineCount; i++)
	{
		typeText(400, tipY1 + 44 + i * 20, 14, lines[i], puzzleLight, puzzlePanel);
	}
	pzText(400, tipY2 - 24, 11, footer, puzzleGold, puzzlePanel);
	Sleep(200);
	while ((GetAsyncKeyState(waitKey) & 0x8000) == 0) Sleep(10);
}

//puts the room back after a tip box was drawn over it
void redrawAfterTip(int px, int py)
{
	drawRoom();
	drawDetective(px, py);
	syncNPC();
	drawStatus(playerHidden(px, py));
	npcLast = GetTickCount64();
}

//first time in the house, all in one box: what the goggles do, press G, then how the uses work
//after the box closes the goggles turn on for free (this first use does not count)
void goggleTutorial(int px, int py)
{
	drawTipFrame("THE GOGGLES", 3);

	const char* page1[] = { "THE GOGGLES LET YOU SEE THE SUSPECT", "WHEREVER HE IS IN THE ROOM." };
	tipPage(page1, 2, "PRESS SPACE TO CONTINUE", VK_SPACE);

	const char* page2[] = { "PUT THEM ON NOW." };
	tipPage(page2, 1, "PRESS G", 'G');

	char usesLine[] = "0 USES IN EACH ROOM, 0 SECONDS EACH.";
	bool first = true;
	for (int i = 0; usesLine[i] != 0; i++)
	{
		if (usesLine[i] != '0') continue;
		usesLine[i] = first ? '0' + goggleUseCount : '0' + (int)(goggleMs / 1000);
		first = false;
	}
	const char* page3[] = { usesLine, "EVERY ROOM HAS ITS OWN USES.", "ALL OF THEM REFILL AFTER A DUEL." };
	tipPage(page3, 3, "PRESS SPACE TO CONTINUE", VK_SPACE);

	redrawAfterTip(px, py);
	startGoggles(px, py);
	goggleUsesLeft[currentRoom]++;
	drawGoggleHUD();
}

//the first duel: how to shoot
void duelTip()
{
	drawTipFrame("HOW TO DUEL", 4);
	const char* page[] = {
		"A COUNTDOWN STARTS: 3, 2, 1.",
		"WHEN IT HITS 1, GET READY.",
		"WHEN FIRE! APPEARS, PRESS SPACE TO SHOOT.",
		"SHOOT BEFORE THAT AND YOU LOSE."
	};
	tipPage(page, 4, "PRESS SPACE TO CONTINUE", VK_SPACE);
}

//one row of life dots
void drawLifePips(int x, int y, int lives, COLORREF fill)
{
	for (int i = 0; i < bossLives; i++)
	{
		bool alive = (i < lives);
		cOval(x + i * 24 - 7, y - 7, x + i * 24 + 7, y + 7, alive ? RGB(20, 10, 10) : RGB(60, 40, 36), alive ? fill : duelGround);
	}
}

//both sets of life dots under the names
void drawBossLives()
{
	drawLifePips(duelPlayerX - 24, 455, bossPlayerLives, RGB(90, 220, 120));
	drawLifePips(duelSuspectX - 24, 455, bossSuspectLives, RGB(230, 60, 50));
}

//the duel scene with the round number and both sides' lives
void drawBossFrame(int playerPose, int suspectPose, int round)
{
	char label[] = "ROUND 0 OF 0";
	label[6] = '0' + round;
	label[11] = '0' + bossRoundMax;
	drawDuel(playerPose, suspectPose);
	drawText(gx(24), gy(46), (int)(18 * gK), label, RGB(235, 205, 160), duelSky);
	drawBossLives();
}

//waits ms milliseconds, true if the shoot key was pressed meanwhile
bool bossWait(int ms)
{
	for (int t = 0; t < ms; t += 5)
	{
		Sleep(5);
		if (GetAsyncKeyState(duelKey) & 0x8000) return true;
	}
	return false;
}

//one round, true if the detective hits him. the kind of round changes: 0 classic, 1 he fakes first, 2 no countdown
bool bossRound(int round)
{
	int idx = round - 1;
	int kind = idx % 3;
	drawBossFrame(0, 0, round);
	while (GetAsyncKeyState(duelKey) & 0x8000) Sleep(10); //let go of the key first
	Sleep(500);

	if (bossPlayerLives == 1 || bossSuspectLives == 1)
	{
		duelText("NEXT HIT DECIDES IT", 40, RGB(255, 190, 60));
		Beep(300, 120);
		Beep(240, 160);
		Sleep(1200);
	}

	bool early = false;
	if (kind == 2)
	{
		duelText("STEADY...", 70, RGB(240, 225, 190));
		Beep(220, 80);
		early = bossWait(900 + rand() % 1500); //nobody counts down, FIRE comes at a random moment
	}
	else
	{
		const char* digits[] = { "3", "2", "1" };
		for (int i = 0; i < 3 && !early; i++)
		{
			duelText(digits[i], 90, RGB(240, 225, 190));
			Beep(500 - i * 40, 50);
			early = bossWait(650);
		}
		if (!early && kind == 1)
		{
			//the fake: he raises his gun, but nobody has said fire
			drawBossFrame(0, 1, round);
			duelText("HE FAKES", 55, RGB(255, 190, 60));
			Beep(160, 100);
			early = bossWait(450);
			if (!early)
			{
				drawBossFrame(0, 0, round);
				early = bossWait(500 + rand() % 900);
			}
		}
	}

	bool playerWins = false;
	if (early)
	{
		duelText("TOO EARLY!", 70, RGB(255, 190, 60));
		Beep(200, 200);
		Sleep(700);
	}
	else
	{
		int lo = bossReactMin[idx], hi = bossReactMax[idx];
		if (kind == 2) { lo -= 40; hi -= 40; } //the quick draw makes him faster
		int suspectTime = lo + rand() % (hi - lo + 1);
		ULONGLONG t0 = GetTickCount64();
		duelText("FIRE!", 90, RGB(255, 70, 50));
		Beep(900, 60);
		while (true)
		{
			if (GetTickCount64() - t0 >= (ULONGLONG)suspectTime) break; //he fires first
			if (GetAsyncKeyState(duelKey) & 0x8000)
			{
				playerWins = true;
				break;
			}
			Sleep(2);
		}
	}

	duelShot(playerWins);
	if (playerWins) bossSuspectLives--;
	else bossPlayerLives--;
	drawBossLives();
	return playerWins;
}

//the final duel: both have 3 lives, every round is harder than the last, first to run out loses
//true if the detective wins
bool bossDuel()
{
	char top[] = "CASE FILE 07";
	char bottom[] = "THE FINAL DUEL";
	bossPlayerLives = bossLives;
	bossSuspectLives = bossLives;

	showStandoffScene();
	playNotes(standoffTune, 5);
	waitForKey();
	beginComic();
	cBars(top, bottom);

	int round = 1;
	while (bossPlayerLives > 0 && bossSuspectLives > 0)
	{
		bool hit = bossRound(round);
		if (bossPlayerLives > 0 && bossSuspectLives > 0)
		{
			if (!hit)
			{
				cRect(0, 36, 800, 300, RGB(120, 10, 10), RGB(120, 10, 10)); //red flash when you are hit
				Sleep(90);
			}
			duelText(hit ? "HE'S HIT!" : "DETECTIVE INSHAL IS HIT!", hit ? 70 : 26, hit ? RGB(90, 220, 120) : RGB(240, 70, 60));
			if (hit) playNotes(hitTune, 3);
			else playNotes(hurtTune, 3);
			Sleep(900);
		}
		round++;
	}

	bool win = (bossSuspectLives <= 0);
	duelText(win ? "DETECTIVE INSHAL WINS" : "DETECTIVE INSHAL LOSES", 30, win ? RGB(90, 220, 120) : RGB(240, 70, 60));
	if (win) playNotes(winTune, 4);
	else playNotes(loseTune, 4);
	waitForKey();
	return win;
}

//he walks up to you slowly and you cannot move. returns when he is next to you
void bossApproach(int px, int py)
{
	int steps = 0; //how many steps he has taken, picks the note
	int pr = (py + boxSize / 2) / tileSize, pc = (px + boxSize / 2) / tileSize;
	while (true)
	{
		FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE)); //keys do nothing now
		int nr = npcY / tileSize, nc = npcX / tileSize;
		if (abs(nr - pr) + abs(nc - pc) <= 1) break;
		int stepR, stepC;
		if (!bfsStep(nr, nc, pr, pc, stepR, stepC)) break; //no way through, the duel starts from here
		if (stepR == pr && stepC == pc) break;
		npcMoveTo(stepR, stepC);
		Beep(creepNotes[steps % 8], 90); //each step is the next note of the boss theme
		Sleep(bossStepMs - 90);
		steps++;
	}
}

//bed -> hidden stairs -> basement. the suspect is waiting down there
void enterBasement(int& px, int& py)
{
	pzRelease(); //let go of E first
	beginComic();
	pzText(400, 170, 50, "BENEATH THE BED", puzzleGold);
	pzText(400, 250, 22, "A HIDDEN STAIRWELL LEADS DOWN INTO THE DARK.", puzzleLight);
	waitForKey();

	currentRoom = basement;
	px = 1 * tileSize;
	py = 9 * tileSize;
	spawnNPC(currentRoom, px, py); //he starts far away on his path
	npcState = 1; //so he is visible
	drawRoom();
	drawDetective(px, py);
	syncNPC();
	drawStatus(playerHidden(px, py));
	promptShown = false;
	Sleep(900);

	bossApproach(px, py);
	Sleep(600);
	for (int i = 0; i < bossLineCount; i++)
	{
		showDialogue("TAHA TAHIR", bossLines[i]);
	}
	bool won = bossDuel();
	resetGoggles();

	if (won)
	{
		//back up the stairs, he is gone for good
		bossDefeated = true;
		currentRoom = bedroom;
		px = 7 * tileSize;
		py = 9 * tileSize;
		npcRoom = noRoom;
		npcState = 0;
		npcPathCount = 0;
	}
	else
	{
		currentRoom = resetTo[basement][0];
		py = resetTo[basement][1] * tileSize;
		px = resetTo[basement][2] * tileSize;
		spawnNPC(currentRoom, px, py);
	}
	drawRoom();
	drawDetective(px, py);
	syncNPC();
	drawStatus(playerHidden(px, py));
	promptShown = false;

	if (won)
	{
		//the new goal: get out of the apartment and drive away
		showDialogue("OBJECTIVE", "TAHA TAHIR IS DOWN. NOW ESCAPE!");
		playNotes(sirenTune, 6); //an alarm starts
		showDialogue("OBJECTIVE", "GET OUT OF THE APARTMENT. GET TO YOUR CAR.");
		drawRoom(); //draws over the dialogue box
		drawDetective(px, py);
		syncNPC();
		drawStatus(playerHidden(px, py));
		pzRelease();
	}
	npcLast = GetTickCount64();
}

//---- the car outside ----

//next to the parked car, once the suspect is beaten
bool nearCar(int px, int py)
{
	if (currentRoom != outside || !bossDefeated || !carParked) return false;
	int row = (py + boxSize / 2) / tileSize;
	int col = (px + boxSize / 2) / tileSize;
	for (int r = row - 1; r <= row + 1; r++)
	{
		for (int c = col - 1; c <= col + 1; c++)
		{
			if (r >= 0 && r < rowCount && c >= 0 && c < colCount && room[r][c] == carTile) return true;
		}
	}
	return false;
}

//puts the saved room back over a rectangle, and fills the margin right of the map
void restoreArea(int x1, int y1, int x2, int y2)
{
	int mapX2 = (x2 < screenWidth) ? x2 : screenWidth;
	if (mapX2 > x1)
	{
		HWND console = GetConsoleWindow();
		HDC dc = GetDC(console);
		BitBlt(dc, x1, y1, mapX2 - x1, y2 - y1, sceneDC, x1, y1, SRCCOPY);
		ReleaseDC(console, dc);
	}
	if (x2 > screenWidth)
	{
		int mx1 = (x1 > screenWidth) ? x1 : screenWidth;
		myRect(mx1, y1, x2, y2, backgroundColor1, backgroundColor1);
	}
}

//after the car drives away: the ending comic, then back to the menu
void finalCutscene()
{
	showEnding();
	backToMenu = true;
}

//E at the car: the detective gets in and drives out of frame to the right
void driveAway(bool& running)
{
	pzRelease(); //let go of E first
	carParked = false;
	drawRoom(); //the room without the car, and without the detective, he is inside it
	int t = tileSize;
	int y = 11 * t, x = 22 * t, prev = x;
	drawCarAt(x, y);
	playNotes(engineTune, 6); //the engine starts
	Sleep(200);
	for (int i = 0; x < screenWidth + 4 * t; i++)
	{
		x += t / 8 + i * t / 24; //speeds up
		restoreArea(prev, y, x, y + 2 * t + 2);
		drawCarAt(x, y);
		prev = x;
		Beep(150 + i * 14 < 800 ? 150 + i * 14 : 800, 20); //the engine revs higher as it speeds up
	}
	restoreArea(prev, y, x + 3 * t + 4, y + 2 * t + 2);
	Sleep(600);
	finalCutscene();
	running = false;
}

//actual gameplay time

//the heart of the game. keeps looping: keys, doors, goggles, npc, evidence
void renderPlayer(int& px, int& py, COLORREF playerColor, COLORREF backgroundColor, bool& running) {

	drawDetective(px, py);
	syncNPC();

	//hidden check

	bool wasHidden = playerHidden(px, py);
	drawStatus(wasHidden);

	bool gWasDown = false;
	bool mWasDown = (GetAsyncKeyState('M') & 0x8000) != 0;

	while (running) {

		int key = CheckKeyPressed();
		if (key == ESCKEY) {
			running = false;
		}
		int newX = px, newY = py;
		if (key == LEFTKEY) newX -= stepSize;
		if (key == RIGHTKEY) newX += stepSize;
		if (key == UPKEY) newY -= stepSize;
		if (key == DOWNKEY) newY += stepSize;

		//collisions

		stayInsideBox(newX, newY);

		//walls and furniture
		if (tileBlocked(newX, py)) newX = px;
		if (tileBlocked(newX, newY)) newY = py;


		//npc
		if (npcRoom == currentRoom) {
			if (objectCollision(newX, py, npcX, npcY, npcX + boxSize, npcY + boxSize)) newX = px;
			if (objectCollision(newX, newY, npcX, npcY, npcX + boxSize, npcY + boxSize)) newY = py;
		}

		if (newX != px || newY != py) {
			eraseDetective(px, py);
			px = newX;
			py = newY;
			drawDetective(px, py);

			bool nowHidden = playerHidden(px, py);
			if (nowHidden != wasHidden) {
				drawStatus(nowHidden);
				wasHidden = nowHidden;
			}

			//door tile changes the room
			int d = findDoor((py + boxSize / 2) / tileSize, (px + boxSize / 2) / tileSize);
			if (d != -1) {
				changeRoom(d, px, py);
				wasHidden = playerHidden(px, py);
				drawStatus(wasHidden);
			}

			//secret: top right corner outside
			if (currentRoom == outside &&
				(py + boxSize / 2) / tileSize == secretRow &&
				(px + boxSize / 2) / tileSize == colCount - 2)
			{
				showSecretScreen(px, py);
				wasHidden = playerHidden(px, py);
			}
		}

		//M key, only counts on press
		bool mDown = (GetAsyncKeyState('M') & 0x8000) != 0;
		if (mDown && !mWasDown)
		{
			pauseToMenu(px, py, running);
			wasHidden = playerHidden(px, py);
			mDown = (GetAsyncKeyState('M') & 0x8000) != 0;
		}
		mWasDown = mDown;

		//G key, only counts on press
		bool gDown = (GetAsyncKeyState('G') & 0x8000) != 0;
		if (gDown && !gWasDown && !gogglesOn && goggleUsesLeft[currentRoom] > 0) startGoggles(px, py);
		gWasDown = gDown;
		updateGoggles(px, py);
		updateAlarm(px, py);

		//npc speed
		DWORD now = GetTickCount64();
		DWORD wait = (npcState == 1) ? chaseMs : patrolMs;
		if (now - npcLast >= wait) {
			npcLast = now;
			updateNPC(px, py);
		}
		syncNPC();

		//npc caught the player
		if (npcCaughtPlayer(px, py)) {
			caughtScenario(px, py);
			wasHidden = playerHidden(px, py);
		}

		//evidence, and the bed once all the puzzles are solved
		int ev = nearEvidence(px, py);
		if (ev != -1 && evidence[ev][3] == 1) ev = -1; //already done
		bool atBed = (ev == -1) && nearBed(px, py);
		bool atCar = (ev == -1) && !atBed && nearCar(px, py);

		if ((ev != -1 || atBed || atCar) && !promptShown) drawPrompt(atCar ? "PRESS E TO DRIVE" : "PRESS E TO INSPECT");
		if (ev == -1 && !atBed && !atCar && promptShown) hidePrompt();

		if (ev != -1 && (GetAsyncKeyState('E') & 0x8000)) {
			handleEvidence(ev, px, py, running);
			wasHidden = playerHidden(px, py);
		}
		else if (atBed && (GetAsyncKeyState('E') & 0x8000)) {
			enterBasement(px, py);
			wasHidden = playerHidden(px, py);
		}
		else if (atCar && (GetAsyncKeyState('E') & 0x8000)) {
			driveAway(running);
		}
		else if (devShortcuts && !bossDefeated && (GetAsyncKeyState(VK_F9) & 0x8000)) {
			puzzleCounter = puzzlesNeeded; //pretend everything is solved
			enterBasement(px, py);
			wasHidden = playerHidden(px, py);
		}

		Sleep(10);
	}
}

//clears the screen to one colour and puts the status panel back
void background(COLORREF color) {
	myRect(0, 0, screenWidth, screenHeight, color, color);
	drawStatus(false);
}

//main menu
const int menuStart = 0, menuInstructions = 1, menuAbout = 2;
const int menuButtonCount = 3;
const char* menuLabels[menuButtonCount] = { "START", "INSTRUCTIONS", "ABOUT" };

//instructions, one line per key
const int keyLineCount = 6;
const char* keyNames[keyLineCount] = { "ARROW KEYS", "E", "G", "SPACE", "M", "ESC" };
const char* keyInfo[keyLineCount] = {
	"MOVE THE DETECTIVE",
	"INSPECT EVIDENCE (STARTS A PUZZLE)",
	"GOGGLES: SHOW THE SUSPECT",
	"SHOOT IN A DUEL, CONFIRM IN PUZZLES",
	"OPEN THE MENU (CONTINUE COMES BACK)",
	"LEAVE A PUZZLE OR QUIT THE GAME"
};

//about text, add more lines here later
const int aboutLineCount = 6;
const char* aboutLines[aboutLineCount] = {
	"APARTMENT 404: THE LURKING SUSPECT",
	" ",
	"Weeks of shedding tears over graphics.cpp, crashing out over stupid logic errors,",
	"and one dedicated 6 hour lock - in session have birthed this wonderful game.",
	"I hope it is as fun to the player as it was entertaining and frustrating to the devs,",
	"and I hope the lurking suspect lingers in your memory long after he's gone. ENJOY!"
};

//dark screen with a gold frame
void drawMenuFrame()
{
	beginComic();
	cRect(24, 24, 776, 476, puzzleGold, puzzleBg);
	cRect(30, 30, 770, 470, puzzlePanel, puzzleBg);
}

//the chosen button glows gold. START turns into CONTINUE mid game
void drawMenuButtons(int selected)
{
	for (int i = 0; i < menuButtonCount; i++)
	{
		int y1 = 228 + i * 62;
		bool on = (i == selected);
		COLORREF border = on ? puzzleGold : RGB(90, 85, 95);
		COLORREF fill = on ? RGB(70, 56, 18) : puzzlePanel;
		cRect(250, y1, 550, y1 + 50, border, fill);
		pzText(400, y1 + 10, 26, (i == menuStart && gameStarted) ? "CONTINUE" : menuLabels[i], on ? puzzleGold : puzzleLight, fill);
	}
}

//title screen
void drawMenu(int selected)
{
	drawMenuFrame();
	pzText(400, 62, 18, "A SHERLOCK HOLMES MYSTERY", RGB(150, 145, 155));
	pzText(400, 92, 60, "APARTMENT 404", puzzleGold);
	pzText(400, 168, 30, "THE LURKING SUSPECT", puzzleLight);
	cRect(200, 214, 600, 216, puzzleGold, puzzleGold);
	drawMenuButtons(selected);
	pzText(400, 440, 16, "UP/DOWN: CHOOSE    ENTER: SELECT    ESC: QUIT", RGB(150, 145, 155));
}

//the how to play page
//the instructions could ot upgrade the game devs gameplay...
void showInstructions()
{
	drawMenuFrame();
	pzText(400, 48, 36, "INSTRUCTIONS", puzzleGold);
	for (int i = 0; i < keyLineCount; i++)
	{
		int y = 108 + i * 44;
		drawText(gx(90), gy(y), (int)(24 * gK), keyNames[i], puzzleGold, puzzleBg);
		drawText(gx(300), gy(y + 2), (int)(20 * gK), keyInfo[i], puzzleLight, puzzleBg);
	}
	pzText(400, 376, 18, "STAY IN THE SHADOWS TO HIDE FROM THE SUSPECT.", puzzleLight);
	pzText(400, 404, 18, "EVERY PUZZLE HAS 30 SECONDS. FAILING SETS OFF THE ALARM.", puzzleLight);
	pzText(400, 440, 16, "PRESS ANY KEY TO GO BACK", RGB(150, 145, 155));
	waitForKey();
}

//the about page
//truly conveys the whole dev process
void showAbout()
{
	drawMenuFrame();
	pzText(400, 48, 36, "ABOUT", puzzleGold);
	for (int i = 0; i < aboutLineCount; i++)
	{
		pzText(400, 140 + i * 40, 22, aboutLines[i], puzzleLight);
	}
	pzText(400, 444, 16, "PRESS ANY KEY TO GO BACK", RGB(150, 145, 155));
	waitForKey();
}

//returns true when the player picks start, false when they quit
bool showMenu()
{
	int selected = 0;
	drawMenu(selected);
	pzRelease();
	while (true)
	{
		int key = pzKey(50);
		if (key == VK_ESCAPE) return false;
		if (key == VK_UP)
		{
			selected = (selected + menuButtonCount - 1) % menuButtonCount;
			drawMenuButtons(selected);
		}
		if (key == VK_DOWN)
		{
			selected = (selected + 1) % menuButtonCount;
			drawMenuButtons(selected);
		}
		if (key == VK_RETURN || key == VK_SPACE)
		{
			if (selected == menuStart) return true;
			if (selected == menuInstructions) showInstructions();
			if (selected == menuAbout) showAbout();
			if (selected != menuStart)
			{
				drawMenu(selected);
				pzRelease();
			}
		}
	}
}

//intro after start: black screen, the text fades in line by line
const int introLineCount = 3;
const char* introLines[introLineCount] = {
	"14 November, 1889",
	"Sir Kamran, tenant of apartment 404, found dead.",
	"Detective Inshal has arrived on the scene of crime."
};
const int introSizes[introLineCount] = { 40, 24, 24 };
const int introY[introLineCount] = { 160, 240, 278 };
const COLORREF introColors[introLineCount] = { RGB(255, 215, 0), RGB(234, 221, 202), RGB(234, 221, 202) };
const COLORREF introHintColor = RGB(150, 145, 155);

//fades one line in, returns true if a key was pressed (skips the rest)
bool fadeInLine(int line, int steps)
{
	for (int i = 1; i <= steps; i++)
	{
		pzText(400, introY[line], introSizes[line], introLines[line], cMix(puzzleBg, introColors[line], i, steps));
		if (pzKey(40) != 0) return true;
	}
	return false;
}

//the story fades in before the game, any key hurries it up
void showIntro()
{
	const char* hint = "PRESS ANY KEY TO START...";
	beginComic();
	pzRelease();
	bool skipped = false;
	for (int i = 0; i < introLineCount && !skipped; i++)
	{
		if (pzKey(i == 0 ? 600 : 800) != 0) skipped = true;
		if (!skipped) skipped = fadeInLine(i, 30);
	}
	if (!skipped && pzKey(800) != 0) skipped = true;
	if (skipped)
	{
		//show everything at once
		for (int i = 0; i < introLineCount; i++)
		{
			pzText(400, introY[i], introSizes[i], introLines[i], introColors[i]);
		}
		pzText(400, 430, 18, hint, introHintColor);
	}
	else
	{
		for (int i = 1; i <= 15; i++)
		{
			pzText(400, 430, 18, hint, cMix(puzzleBg, introHintColor, i, 15));
			Sleep(40);
		}
	}
	waitForKey();
}

//puts everything back to the start, used when the game goes back to the menu
void resetGame()
{
	for (int i = 0; i < evidenceCount; i++) evidence[i][3] = 0;
	puzzleCounter = 0;
	bossDefeated = false;
	carParked = true;
	for (int i = 0; i < roomCount; i++) goggleUsesLeft[i] = goggleUseCount;
	gogglesOn = false;
	alarmOn = false;
	alarmRed = false;
	npcRoom = noRoom;
	npcPathCount = 0;
	npcState = 0;
	npcDrawn = false;
	promptShown = false;
}

//maximizing takes a moment, so wait until the window size has stopped changing
//(reading it too early gives the old size and the menu is drawn for the wrong size)
void waitForWindowSize(int& w, int& h)
{
	RECT r = { 0, 0, 0, 0 };
	int lastW = -1, lastH = -1, stableCount = 0;
	for (int i = 0; i < 50 && stableCount < 5; i++) //up to 5 seconds, stops after 0.5 s without a change
	{
		Sleep(100);
		GetClientRect(GetConsoleWindow(), &r);
		if (r.right == lastW && r.bottom == lastH && r.right > 0) stableCount++;
		else stableCount = 0;
		lastW = r.right;
		lastH = r.bottom;
	}
	w = lastW;
	h = lastH;
}

//where it all begins: size the window, show the menu, play, repeat
int main() {
	srand((unsigned)time(0));
	ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);

	//full size window
	int clientW = 0, clientH = 0;
	waitForWindowSize(clientW, clientH);
	if (clientW <= 0 || clientH <= 0) { clientW = 1280; clientH = 720; } //could not be read, use a safe size

	//fit the map in the terminal
	//height sets the tile size, then as many columns as fit (32 to maxColCount)
	tileSize = clientH / rowCount;
	colCount = clientW / tileSize;
	if (colCount < 32) colCount = 32;
	if (colCount > maxColCount) colCount = maxColCount;
	if (clientW / colCount < tileSize) tileSize = clientW / colCount; //narrow window, shrink the tiles
	initDoors();
	boxSize = tileSize;
	stepSize = tileSize;
	screenWidth = colCount * tileSize;
	screenHeight = rowCount * tileSize;

	hideCursor();

	//menu first, closing it quits the game. after the ending the game comes back here
	ClearScreen(); //wipe any text the console printed while it was resizing
	myRect(0, 0, clientW, clientH, RGB(4, 4, 6), RGB(4, 4, 6));
	while (showMenu())
	{
		showIntro();
		resetGame();
		backToMenu = false;

		//start outside
		currentRoom = outside;
		int px = outsideCol * tileSize, py = outsideRow * tileSize;

		bool running = true;

		//fill the margin, draw the room
		myRect(0, 0, clientW, clientH, backgroundColor1, backgroundColor1);
		initScene();
		background(backgroundColor1);
		drawRoom();
		spawnNPC(currentRoom, px, py); //no path outside, so no npc yet
		npcLast = GetTickCount64();
		gameStarted = true;
		renderPlayer(px, py, playerColor, backgroundColor1, running);
		gameStarted = false;

		DeleteObject(alarmBmp);
		DeleteDC(alarmDC);
		DeleteObject(goggleBmp);
		DeleteDC(goggleDC);
		DeleteObject(sceneBmp);
		DeleteDC(sceneDC);

		if (!backToMenu) break; //ESC anywhere else quits the game
		myRect(0, 0, clientW, clientH, RGB(4, 4, 6), RGB(4, 4, 6));
	}
	return 0;
}


