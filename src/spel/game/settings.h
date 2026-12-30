// What the race was started with: game.ini, raser.ini. Defined in gm_ini.cpp; the names are ours,
// most after the key in the file.
#ifndef SETTINGS_H
#define SETTINGS_H

const int MAX_STAGES = 30;

// The members lie at odd addresses, so the record is packed.
#pragma pack(push, 1)
struct StageRecord
{
    int m_isCity; // 0 is a road from start to finish, 1 a circuit
    char m_mapName[14];
    char m_textures[4][14];
    char m_lowSky[14];
    char m_highSky[14];
    char m_name[30];
    char m_music;
    short m_ambientRed;
    short m_ambientGreen;
    short m_ambientBlue;
    int m_timer;
};
#pragma pack(pop)

extern StageRecord g_stages[MAX_STAGES]; // 0x0054b914
extern int g_resolution;                 // 0x0054cb82
extern int g_isPaletteMode;              // 0x0054cb86: 256 colors
extern int g_stage;                      // 0x0054cb8a
extern int g_gameState;                  // 0x0054cb92
extern int g_background;                 // 0x0054cb96
extern int g_visibleChunks;              // 0x0054cba2
extern int g_unk0x0054cba6;              // the object type of a shadow
extern int g_textureCopy;                // 0x0054cbba
extern int g_unk0x0054cbc2;
extern int g_unk0x0054cbc6;              // "difficulty" in game.ini
extern int g_frame;                      // 0x0054cbce
extern int g_lapCount;                   // 0x0054cbee
extern int g_alphaBlending;              // 0x0054cc32
extern int g_tweakMode;                  // 0x0054cc3e
extern int g_isBritish;                  // 0x0054cc42: the cars keep left
extern int g_league;                     // 0x0054cc46: 0 to 2

#endif
