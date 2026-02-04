#include "ConsoleHelper.h"
#include <windows.h>
#include <iostream>
#include <conio.h>
#include <string>
using namespace std;

void ConsoleHelper::setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void ConsoleHelper::gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void ConsoleHelper::drawBox(int x, int y, int width, int height, int color) {
    setColor(color);
    gotoxy(x, y);
    cout << char(201);
    for (int i = 0; i < width - 2; i++) cout << char(205);
    cout << char(187);
    
    for (int i = 1; i < height - 1; i++) {
        gotoxy(x, y + i);
        cout << char(186);
        gotoxy(x + width - 1, y + i);
        cout << char(186);
    }
    
    gotoxy(x, y + height - 1);
    cout << char(200);
    for (int i = 0; i < width - 2; i++) cout << char(205);
    cout << char(188);
    setColor(COLOR_WHITE);
}

void ConsoleHelper::drawFilledBox(int x, int y, int width, int height, int bgColor, int borderColor) {
    setColor(bgColor);
    for (int i = 1; i < height - 1; i++) {
        gotoxy(x + 1, y + i);
        for (int j = 1; j < width - 1; j++) {
            cout << " ";
        }
    }
    drawBox(x, y, width, height, borderColor);
}

void ConsoleHelper::drawShadowBox(int x, int y, int width, int height, int color) {
    drawBox(x, y, width, height, color);
    
    setColor(COLOR_GRAY);
    for (int i = 1; i <= height; i++) {
        gotoxy(x + width, y + i);
        cout << char(176);
    }
    for (int i = 2; i <= width; i++) {
        gotoxy(x + i, y + height);
        cout << char(176);
    }
    setColor(COLOR_WHITE);
}

void ConsoleHelper::clearScreen() {
    system("cls");
}

void ConsoleHelper::drawTitle() {
    clearScreen();
    drawFilledBox(15, 1, 90, 7, COLOR_BLUE, COLOR_LIGHT_CYAN);
    setColor(COLOR_LIGHT_YELLOW);
    gotoxy(35, 3);
    cout << "TRAIN TICKET RESERVATION SYSTEM";
    gotoxy(35, 4);
    cout << "-------------------------------";
    gotoxy(38, 5);
    cout << "Advanced Ticket Management";
    setColor(COLOR_WHITE);
}

void ConsoleHelper::showLoading(const string& message) {
    drawTitle();
    drawShadowBox(30, 15, 50, 5, COLOR_LIGHT_YELLOW);
    gotoxy(35, 17);
    setColor(COLOR_LIGHT_GREEN);
    cout << message;
    setColor(COLOR_LIGHT_CYAN);
    for (int i = 0; i < 6; i++) {
        cout << ".";
        Sleep(150);
    }
    setColor(COLOR_WHITE);
}

void ConsoleHelper::showMessage(const string& message, int type) {
    int color;
    char icon;
    if(type == 0) { color = COLOR_LIGHT_GREEN; icon = 'V'; }
    else if(type == 1) { color = COLOR_LIGHT_RED; icon = 'X'; }
    else if(type == 2) { color = COLOR_LIGHT_YELLOW; icon = '!'; }
    else { color = COLOR_LIGHT_CYAN; icon = 'i'; }
    
    setColor(color);
    cout << " [" << icon << "] " << message;
    setColor(COLOR_WHITE);
}

void ConsoleHelper::pressAnyKey() {
    gotoxy(35, 28);
    setColor(COLOR_GRAY);
    cout << "Press any key to continue...";
    setColor(COLOR_WHITE);
    _getch();
}

void ConsoleHelper::drawMenuHeader(const string& title, char icon) {
    setColor(COLOR_LIGHT_CYAN);
    gotoxy(45, 15);
    cout << icon << " " << title << " " << icon;
    setColor(COLOR_WHITE);
}