#ifndef CONSOLEHELPER_H
#define CONSOLEHELPER_H

#include <string>
using namespace std;

class ConsoleHelper {
private:
    static const int COLOR_BLACK = 0;
    static const int COLOR_BLUE = 1;
    static const int COLOR_GREEN = 2;
    static const int COLOR_CYAN = 3;
    static const int COLOR_RED = 4;
    static const int COLOR_MAGENTA = 5;
    static const int COLOR_YELLOW = 6;
    static const int COLOR_WHITE = 7;
    static const int COLOR_GRAY = 8;
    static const int COLOR_LIGHT_BLUE = 9;
    static const int COLOR_LIGHT_GREEN = 10;
    static const int COLOR_LIGHT_CYAN = 11;
    static const int COLOR_LIGHT_RED = 12;
    static const int COLOR_LIGHT_MAGENTA = 13;
    static const int COLOR_LIGHT_YELLOW = 14;
    static const int COLOR_BRIGHT_WHITE = 15;
    
public:
    void setColor(int color);
    void gotoxy(int x, int y);
    void drawBox(int x, int y, int width, int height, int color);
    void drawFilledBox(int x, int y, int width, int height, int bgColor, int borderColor);
    void drawShadowBox(int x, int y, int width, int height, int color);
    void clearScreen();
    void drawTitle();
    void showLoading(const string& message);
    void showMessage(const string& message, int type);
    void pressAnyKey();
    void drawMenuHeader(const string& title, char icon);
};

#endif