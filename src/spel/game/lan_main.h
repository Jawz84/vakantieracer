// The texts of the game in the language of the player. Defined in lan_main.cpp; the names are ours.
#ifndef LAN_MAIN_H
#define LAN_MAIN_H

const int MAX_TEXTS = 200;
const int TEXT_SIZE = 256;

extern int g_textCount;                    // 0x0054e5a0
extern char g_texts[MAX_TEXTS][TEXT_SIZE]; // 0x0054e5a4

int CheckTextIndex(int index);
void LoadTexts();

#define GET_TEXT(index) g_texts[CheckTextIndex(index)]

#endif
