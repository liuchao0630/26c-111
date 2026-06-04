#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <windows.h>
#include <string>
#include <vector>

struct Button {
    int x, y, w, h;
    std::string label;
    int id;
    bool hovered;

    bool isInside(int mx, int my) {
        return mx >= x && mx < x + w && my >= y && my < y + h;
    }
};

class ConsoleUI {
private:
    HANDLE hOut;
    HANDLE hIn;
    DWORD prevMode;

public:
    ConsoleUI();
    ~ConsoleUI();

    void setCursorPos(int x, int y);
    void setColor(int color);
    void drawBox(int x, int y, int w, int h, bool doubleLine = false);
    void drawButton(const Button& btn);
    void clearArea(int x, int y, int w, int h);
    
    void initMouseSupport();
    void restoreMode();
    
    // Mouse interaction
    INPUT_RECORD readInput();
};

#endif
