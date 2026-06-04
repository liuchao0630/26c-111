#include "ConsoleUI.h"
#include <iostream>

ConsoleUI::ConsoleUI() {
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    hIn = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(hIn, &prevMode);
}

ConsoleUI::~ConsoleUI() {
    restoreMode();
}

void ConsoleUI::setCursorPos(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hOut, pos);
}

void ConsoleUI::setColor(int color) {
    SetConsoleTextAttribute(hOut, color);
}

void ConsoleUI::drawBox(int x, int y, int w, int h, bool doubleLine) {
    const char* chars = doubleLine ? "╔╗╚╝═║" : "┌┐└┘─│";
    // This is a simplified drawing, using basic characters for compatibility
    setCursorPos(x, y); std::cout << "+";
    for(int i=0; i<w-2; ++i) std::cout << "-";
    std::cout << "+";
    for(int i=1; i<h-1; ++i) {
        setCursorPos(x, y + i); std::cout << "|";
        setCursorPos(x + w - 1, y + i); std::cout << "|";
    }
    setCursorPos(x, y + h - 1); std::cout << "+";
    for(int i=0; i<w-2; ++i) std::cout << "-";
    std::cout << "+";
}

void ConsoleUI::drawButton(const Button& btn) {
    if (btn.hovered) setColor(0x70); // Inverse color
    else setColor(0x07); // Normal color

    drawBox(btn.x, btn.y, btn.w, btn.h);
    setCursorPos(btn.x + (btn.w - btn.label.length()) / 2, btn.y + btn.h / 2);
    std::cout << btn.label;
    setColor(0x07);
}

void ConsoleUI::initMouseSupport() {
    DWORD mode = prevMode | ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS;
    mode &= ~ENABLE_QUICK_EDIT_MODE; // Crucial for mouse support
    SetConsoleMode(hIn, mode);
}

void ConsoleUI::restoreMode() {
    SetConsoleMode(hIn, prevMode);
}

INPUT_RECORD ConsoleUI::readInput() {
    INPUT_RECORD ir;
    DWORD read;
    ReadConsoleInput(hIn, &ir, 1, &read);
    return ir;
}

void ConsoleUI::clearArea(int x, int y, int w, int h) {
    std::string space(w, ' ');
    for(int i=0; i<h; ++i) {
        setCursorPos(x, y+i);
        std::cout << space;
    }
}
