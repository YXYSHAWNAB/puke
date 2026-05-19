#include <graphics.h>
#include <conio.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARD 20
#define CARD_W 75
#define CARD_H 110

int playerCards[MAX_CARD];
int computerCards[MAX_CARD];
int playerCardNum = 10;
int computerCardNum = 10;
bool gameOver = false;
bool isPlayerTurn = true;

int playerCardColor[MAX_CARD];
int computerCardColor[MAX_CARD];

#define SAVE_FILE "save.dat"

void initCards();
void drawUI();
void drawCard(int x, int y, int num, int color, bool show);
void showMessage(const char* msg);
void showInputMessage(const char* prefix, int num);
int getComputerGuess(int min, int max);
void addPlayerCard(int num, int color);
void addComputerCard(int num, int color);
void playerRound();
void computerRound();

void saveGame() {
    FILE* f = fopen(SAVE_FILE, "wb");
    if (!f) return;
    fwrite(&playerCardNum, sizeof(int), 1, f);
    fwrite(&computerCardNum, sizeof(int), 1, f);
    fwrite(&isPlayerTurn, sizeof(bool), 1, f);
    fwrite(playerCards, sizeof(int), playerCardNum, f);
    fwrite(computerCards, sizeof(int), computerCardNum, f);
    fwrite(playerCardColor, sizeof(int), playerCardNum, f);
    fwrite(computerCardColor, sizeof(int), computerCardNum, f);
    fclose(f);
}

bool loadGame() {
    FILE* f = fopen(SAVE_FILE, "rb");
    if (!f) return false;
    fread(&playerCardNum, sizeof(int), 1, f);
    fread(&computerCardNum, sizeof(int), 1, f);
    fread(&isPlayerTurn, sizeof(bool), 1, f);
    fread(playerCards, sizeof(int), playerCardNum, f);
    fread(computerCards, sizeof(int), computerCardNum, f);
    fread(playerCardColor, sizeof(int), playerCardNum, f);
    fread(computerCardColor, sizeof(int), computerCardNum, f);
    fclose(f);
    return true;
}

int main() {
    initgraph(800, 600);
    srand((unsigned)time(NULL));
    setbkcolor(RGB(29, 115, 60));
    setbkmode(TRANSPARENT);
	
    drawUI();
    showMessage("是否读取存档？1=是 0=新游戏");
    int load;
    scanf("%d", &load);

    if (load == 1 && loadGame()) {
        showMessage("成功读取存档！");
    } else {
        initCards();
        showMessage("新游戏开始！");
    }

    Sleep(1000);

    while (!gameOver) {
        drawUI();
        if (isPlayerTurn) playerRound();
        else computerRound();
        isPlayerTurn = !isPlayerTurn;
        saveGame();
        Sleep(2000);
    }

    drawUI();
    if (playerCardNum <= 0)
        showMessage("游戏结束：你输了！电脑获胜！");
    else
        showMessage("游戏结束：恭喜你！你赢了！");

    _getch();
    closegraph();
    return 0;
}

void initCards() {
    for (int i = 0; i < 10; i++) {
        playerCards[i] = rand() % 13 + 1;
        playerCardColor[i] = rand() % 2;
        computerCards[i] = rand() % 13 + 1;
        computerCardColor[i] = rand() % 2;
    }
    playerCardNum = 10;
    computerCardNum = 10;
    isPlayerTurn = true;
}

void addPlayerCard(int num, int color) {
    if (playerCardNum >= MAX_CARD) return;
    playerCards[playerCardNum] = num;
    playerCardColor[playerCardNum++] = color;
}

void addComputerCard(int num, int color) {
    if (computerCardNum >= MAX_CARD) return;
    computerCards[computerCardNum] = num;
    computerCardColor[computerCardNum++] = color;
}

void drawUI() {
    cleardevice();
    setbkcolor(RGB(29, 115, 60));

    settextcolor(WHITE);
    settextstyle(36, 0, "微软雅黑");
    outtextxy(270, 30, "扑克牌猜牌对战");

    settextstyle(22, 0, "微软雅黑");
    char txt[60];
    sprintf(txt, "你的牌数：%d", playerCardNum);
    outtextxy(80, 100, txt);
    sprintf(txt, "电脑牌数：%d", computerCardNum);
    outtextxy(630, 100, txt);

    outtextxy(180, 520, "规则：你出→电脑猜 | 电脑出→你猜 | 无牌即输");
    outtextxy(250, 550, "猜对赢牌，猜错输牌");

    for (int i = 0; i < 3; i++)
        drawCard(600 - i * 12, 180 + i * 5, 0, 0, false);

    for (int i = 0; i < playerCardNum; i++)
        drawCard(100 + i * 82, 380, playerCards[i], playerCardColor[i], true);
}

void drawCard(int x, int y, int num, int color, bool show) {
    setfillcolor(WHITE);
    setlinecolor(RGB(200, 200, 200));
    setlinestyle(PS_SOLID, 3);
    fillroundrect(x, y, x + CARD_W, y + CARD_H, 8, 8);

    if (!show) {
        setfillcolor(RGB(160, 0, 0));
        solidroundrect(x + 4, y + 4, x + CARD_W - 4, y + CARD_H - 4, 6, 6);
        setlinecolor(WHITE);
        rectangle(x + 10, y + 10, x + CARD_W - 10, y + CARD_H - 10);
        return;
    }

    char numStr[10];
    sprintf(numStr, "%d", num);

    if (color == 0) settextcolor(BLACK);
    else settextcolor(RED);

    settextstyle(28, 0, "微软雅黑");
    outtextxy(x + 8, y + 6, numStr);

    setfillcolor(color == 0 ? BLACK : RED);
    solidrectangle(x + 12, y + 40, x + 28, y + 56);
}

// ===================== 彻底删除背景框！只写字，不挡牌 =====================
void showMessage(const char* msg) {
    // 每次先把上一行文字擦掉（用背景色覆盖）
    setfillcolor(RGB(29, 115, 60));
    solidrectangle(180, 240, 570, 270);
    
    // 只画黄色文字，无背景！
    settextcolor(YELLOW);
    settextstyle(28, 0, "微软雅黑");
    outtextxy(180, 240, msg);
}

void showInputMessage(const char* prefix, int num) {
    setfillcolor(RGB(29, 115, 60));
    solidrectangle(180, 240, 620, 270);
    
    settextcolor(YELLOW);
    settextstyle(28, 0, "微软雅黑");
    char msg[100];
    sprintf(msg, "%s %d", prefix, num);
    outtextxy(180, 240, msg);
}

int getComputerGuess(int min, int max) {
    if (min > max) { int t = min; min = max; max = t; }
    return min + rand() % (max - min + 1);
}

void playerRound() {
    showMessage("===== 你的回合 =====");
    Sleep(800);

    showMessage("请输入你要出的牌：");
    int outCard;
    scanf("%d", &outCard);
    showInputMessage("你出的牌是：", outCard);
    Sleep(800);

    bool hasCard = false;
    int idx = -1;
    for (int i = 0; i < playerCardNum; i++) {
        if (playerCards[i] == outCard) {
            hasCard = true;
            idx = i;
            break;
        }
    }
    if (!hasCard) {
        showMessage("错误：你没有这张牌！");
        Sleep(1500);
        return;
    }

    showMessage("输入范围最小值：");
    int minNum; scanf("%d", &minNum);
    showInputMessage("最小值：", minNum);
    Sleep(500);

    showMessage("输入范围最大值：");
    int maxNum; scanf("%d", &maxNum);
    showInputMessage("最大值：", maxNum);
    Sleep(800);

    int guess = getComputerGuess(minNum, maxNum);
    char msg[100];
    sprintf(msg, "电脑猜：%d  你的牌：%d", guess, outCard);
    showMessage(msg);
    Sleep(1200);

    if (guess == outCard) {
        int col = playerCardColor[idx];
        playerCardNum--;
        for (int i = idx; i < playerCardNum; i++) {
            playerCards[i] = playerCards[i + 1];
            playerCardColor[i] = playerCardColor[i + 1];
        }
        addComputerCard(outCard, col);
        showMessage("电脑猜对！你失去1张牌！");
    } else {
        computerCardNum--;
        addPlayerCard(rand() % 13 + 1, rand() % 2);
        showMessage("电脑猜错！你获得1张牌！");
    }

    if (playerCardNum <= 0 || computerCardNum <= 0) gameOver = true;
}

void computerRound() {
    showMessage("===== 电脑回合 =====");
    Sleep(800);

    int idx = rand() % computerCardNum;
    int comCard = computerCards[idx];

    int minC = comCard - (rand() % 4 + 1);
    int maxC = comCard + (rand() % 4 + 1);
    if (minC < 1) minC = 1;
    if (maxC > 13) maxC = 13;

    char msg[100];
    sprintf(msg, "电脑出牌，范围：%d ~ %d", minC, maxC);
    showMessage(msg);
    Sleep(1500);

    showMessage("请输入你的猜测：");
    int yourGuess;
    scanf("%d", &yourGuess);
    showInputMessage("你猜的是：", yourGuess);
    Sleep(1000);

    sprintf(msg, "电脑的牌是：%d", comCard);
    showMessage(msg);
    Sleep(1000);

    if (yourGuess == comCard) {
        int col = computerCardColor[idx];
        computerCardNum--;
        for (int i = idx; i < computerCardNum; i++) {
            computerCards[i] = computerCards[i + 1];
            computerCardColor[i] = computerCardColor[i + 1];
        }
        addPlayerCard(comCard, col);
        showMessage("你猜对！获得电脑1张牌！");
    } else {
        playerCardNum--;
        addComputerCard(rand() % 13 + 1, rand() % 2);
        showMessage("你猜错！失去1张牌！");
    }

    if (playerCardNum <= 0 || computerCardNum <= 0) gameOver = true;
}
