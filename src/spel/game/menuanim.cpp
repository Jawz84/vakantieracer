// The animations of the menus. Original file: RED\Game\prog\Menuanim.cpp. The names are ours; the
// messages call LoadMenuAnims init_anims.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <io.h>

#include "../dxdraw/filepath.h"
#include "../dxdraw/initlib.h"
#include "../dxdraw/sprite.h"
#include "menuanim.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Menuanim.cpp"

const int ERROR_MEMORY = 2000;

// GLOBAL: SPEL 0x004ff1d8
Frame g_menuFrames0[] = {{2, 30}};

// GLOBAL: SPEL 0x004ff1e0
Frame g_menuFrames1[] = {{2, 63}};

// GLOBAL: SPEL 0x004ff1e8
Frame g_menuFrames2[] = {{2, 59}, {2, 60}, {2, 61}, {2, 62}};

// GLOBAL: SPEL 0x004ff208
Frame g_menuFrames3[] = {{2, 3}, {2, 2}, {2, 1}, {2, 4}};

// GLOBAL: SPEL 0x004ff228
Frame g_menuFrames4[] = {{2, 75}};

// GLOBAL: SPEL 0x004ff230
Frame g_menuFrames5[] = {{2, 71}};

// GLOBAL: SPEL 0x004ff238
Frame g_menuFrames6[] = {{2, 74}};

// GLOBAL: SPEL 0x004ff240
Frame g_menuFrames7[] = {{2, 70}};

// GLOBAL: SPEL 0x004ff248
Frame g_menuFrames8[] = {{2, 67}};

// GLOBAL: SPEL 0x004ff250
Frame g_menuFrames9[] = {{2, 73}};

// GLOBAL: SPEL 0x004ff258
Frame g_menuFrames10[] = {{2, 76}, {2, 68}};

// GLOBAL: SPEL 0x004ff268
Frame g_menuFrames11[] = {{2, 77}, {2, 78}};

// GLOBAL: SPEL 0x004ff278
Frame g_menuFrames12[] = {{2, 72}};

// GLOBAL: SPEL 0x004ff280
Frame g_menuFrames13[] = {{2, 69}};

// GLOBAL: SPEL 0x004ff288
Frame g_menuFrames14[] = {{2, 6}};

// GLOBAL: SPEL 0x004ff290
Frame g_menuFrames15[] = {{2, 35}};

// GLOBAL: SPEL 0x004ff298
Frame g_menuFrames16[] = {{2, 47}};

// GLOBAL: SPEL 0x004ff2a0
Frame g_menuFrames17[] = {{2, 18}};

// GLOBAL: SPEL 0x004ff2a8
Frame g_menuFrames18[] = {{2, 34}};

// GLOBAL: SPEL 0x004ff2b0
Frame g_menuFrames19[] = {{2, 5}};

// GLOBAL: SPEL 0x004ff2b8
Frame g_menuFrames20[] = {
    {2, 48}, {2, 49}, {2, 50}, {2, 51}, {2, 52}, {2, 53}, {2, 54}, {2, 55}, {2, 56}, {2, 57}, {2, 58},
};

// GLOBAL: SPEL 0x004ff310
Frame g_menuFrames21[] = {
    {2, 19}, {2, 20}, {2, 21}, {2, 22}, {2, 23}, {2, 24}, {2, 25}, {2, 26}, {2, 27}, {2, 28}, {2, 29},
};

// GLOBAL: SPEL 0x004ff368
Frame g_menuFrames22[] = {
    {2, 37}, {2, 38}, {2, 39}, {2, 40}, {2, 41}, {2, 42}, {2, 43}, {2, 44}, {2, 45}, {2, 46},
};

// GLOBAL: SPEL 0x004ff3b8
Frame g_menuFrames23[] = {
    {2, 7}, {2, 8}, {2, 9}, {2, 10}, {2, 11}, {2, 12}, {2, 13}, {2, 14}, {2, 15}, {2, 16}, {2, 17},
};

// GLOBAL: SPEL 0x004ff410
Frame g_menuFrames24[] = {{2, 155}, {2, 156}, {2, 152}, {2, 154}, {2, 153}};

// GLOBAL: SPEL 0x004ff438
Frame g_menuFrames25[] = {{2, 160}, {2, 161}, {2, 158}, {2, 159}, {2, 157}};

// GLOBAL: SPEL 0x004ff460
Frame g_menuFrames26[] = {
    {2, 121}, {2, 122}, {2, 109}, {2, 110}, {2, 111}, {2, 112}, {2, 113}, {2, 114}, {2, 119}, {2, 120},
    {2, 115}, {2, 116}, {2, 117}, {2, 118},
};

// GLOBAL: SPEL 0x004ff4d0
Frame g_menuFrames27[] = {
    {2, 135}, {2, 136}, {2, 123}, {2, 124}, {2, 125}, {2, 126}, {2, 127}, {2, 128}, {2, 133}, {2, 134},
    {2, 129}, {2, 130}, {2, 131}, {2, 132},
};

// GLOBAL: SPEL 0x004ff540
Frame g_menuFrames28[] = {{2, 162}, {2, 163}, {2, 164}, {2, 165}};

// GLOBAL: SPEL 0x004ff560
Frame g_menuFrames29[] = {{2, 174}, {2, 175}, {2, 176}, {2, 177}};

// GLOBAL: SPEL 0x004ff580
Frame g_menuFrames30[] = {{2, 166}, {2, 167}, {2, 168}, {2, 169}};

// GLOBAL: SPEL 0x004ff5a0
Frame g_menuFrames31[] = {{2, 178}, {2, 179}, {2, 180}, {2, 181}};

// GLOBAL: SPEL 0x004ff5c0
Frame g_menuFrames32[] = {{2, 170}, {2, 171}, {2, 172}, {2, 173}};

// GLOBAL: SPEL 0x004ff5e0
Frame g_menuFrames33[] = {{2, 182}, {2, 183}, {2, 184}, {2, 185}};

// GLOBAL: SPEL 0x004ff600
Frame g_menuFrames34[] = {{2, 80}, {2, 79}, {2, 81}, {2, 82}};

// GLOBAL: SPEL 0x004ff620
Frame g_menuFrames35[] = {{2, 91}, {2, 92}, {2, 93}, {2, 94}};

// GLOBAL: SPEL 0x004ff640
Frame g_menuFrames36[] = {{2, 83}, {2, 84}, {2, 85}, {2, 86}};

// GLOBAL: SPEL 0x004ff660
Frame g_menuFrames37[] = {{2, 95}, {2, 96}, {2, 97}, {2, 98}};

// GLOBAL: SPEL 0x004ff680
Frame g_menuFrames38[] = {{2, 87}, {2, 88}, {2, 89}, {2, 90}};

// GLOBAL: SPEL 0x004ff6a0
Frame g_menuFrames39[] = {{2, 99}, {2, 100}, {2, 101}, {2, 102}};

// GLOBAL: SPEL 0x004ff6c0
Frame g_menuFrames40[] = {{2, 186}, {2, 107}};

// GLOBAL: SPEL 0x004ff6d0
Frame g_menuFrames41[] = {{2, 106}, {2, 108}};

// GLOBAL: SPEL 0x004ff6e0
Frame g_menuFrames42[] = {{2, 104}, {2, 103}, {2, 105}};

// GLOBAL: SPEL 0x004ff6f8
Frame g_menuFrames43[] = {{2, 64}, {2, 65}, {2, 66}};

// GLOBAL: SPEL 0x004ff710
Frame g_menuFrames44[] = {{2, 31}, {2, 32}, {2, 33}};

// Lists of animations in g_menuAnims. They end with -1.
// GLOBAL: SPEL 0x004ff728
int g_paletteAnims[] = {5, 1, 13, 8, 10, 2, 7, 43, 15, 16, 18, 22, 20, -1};

// GLOBAL: SPEL 0x004ff760
int g_colorAnims[] = {0, 44, 3, 4, 6, 9, 11, 12, 14, 17, 19, 23, 21, -1};

// GLOBAL: SPEL 0x004ff798
int g_paletteAnims2[] = {42, 40, 28, 30, 32, 34, 36, 38, 24, 26, -1};

// GLOBAL: SPEL 0x004ff7c4
int g_colorAnims2[] = {42, 41, 29, 31, 33, 35, 37, 39, 25, 27, -1};

// GLOBAL: SPEL 0x004ff7f0
Animation g_menuAnims[] = {
    {1, 1, g_menuFrames0}, {1, 1, g_menuFrames1}, {4, 1, g_menuFrames2}, {4, 1, g_menuFrames3},
    {1, 1, g_menuFrames4}, {1, 1, g_menuFrames5}, {1, 1, g_menuFrames6}, {1, 1, g_menuFrames7},
    {1, 1, g_menuFrames8}, {1, 1, g_menuFrames9}, {2, 1, g_menuFrames10}, {2, 1, g_menuFrames11},
    {1, 1, g_menuFrames12}, {1, 1, g_menuFrames13}, {1, 1, g_menuFrames14}, {1, 1, g_menuFrames15},
    {1, 1, g_menuFrames16}, {1, 1, g_menuFrames17}, {1, 1, g_menuFrames18}, {1, 1, g_menuFrames19},
    {11, 1, g_menuFrames20}, {11, 1, g_menuFrames21}, {10, 1, g_menuFrames22}, {11, 1, g_menuFrames23},
    {5, 1, g_menuFrames24}, {5, 1, g_menuFrames25}, {14, 1, g_menuFrames26}, {14, 1, g_menuFrames27},
    {4, 1, g_menuFrames28}, {4, 1, g_menuFrames29}, {4, 1, g_menuFrames30}, {4, 1, g_menuFrames31},
    {4, 1, g_menuFrames32}, {4, 1, g_menuFrames33}, {4, 1, g_menuFrames34}, {4, 1, g_menuFrames35},
    {4, 1, g_menuFrames36}, {4, 1, g_menuFrames37}, {4, 1, g_menuFrames38}, {4, 1, g_menuFrames39},
    {2, 1, g_menuFrames40}, {2, 1, g_menuFrames41}, {3, 1, g_menuFrames42}, {3, 1, g_menuFrames43},
    {3, 1, g_menuFrames44}, {-1, -1, 0},
};

// GLOBAL: SPEL 0x0054e404
char g_indexPath[200];

// GLOBAL: SPEL 0x0054e4cc
char g_imagePath[200];

// GLOBAL: SPEL 0x0054e594
int g_areMenuAnimsLoaded = 0;

// Nothing calls it.
// FUNCTION: SPEL 0x00441ca0
int LoadMenuAnims()
{
    if (_access(ResolvePath(g_imagePath, "rc.img"), 0) == -1)
        FatalError("Could not open %s", ResolvePath(g_imagePath, "rc.img"));
    if (_access(ResolvePath(g_indexPath, "rc.ind"), 0) == -1)
        FatalError("Could not open %s", ResolvePath(g_indexPath, "rc.ind"));
    if (SetAnimations(g_menuAnims))
        FatalError("not enough memory for animations");
    if (OpenImages(ResolvePath(g_imagePath, "rc.img"), IMAGE_MEMORY))
        FatalError("Not enough memory for animation data");
    ClearImageList();
    g_areMenuAnimsLoaded = 1;
    return 0;
}

// FUNCTION: SPEL 0x00441d80
int LoadMenuAnims(int flags)
{
    if (_access(ResolvePath(g_imagePath, "rc.img"), 0) == -1)
        FatalError("Could not open %s", ResolvePath(g_imagePath, "rc.img"));
    if (_access(ResolvePath(g_indexPath, "rc.ind"), 0) == -1)
        FatalError("Could not open %s", ResolvePath(g_indexPath, "rc.ind"));
    if (SetAnimations(g_menuAnims))
        FatalError("not enough memory for animations");
    if (OpenImages(ResolvePath(g_imagePath, "rc.img"), flags))
        FatalError("Not enough memory for animation data");
    ClearImageList();
    g_areMenuAnimsLoaded = 1;
    return 0;
}

// FUNCTION: SPEL 0x00441e60
int StartPaletteMenuAnims()
{
    if (!g_areMenuAnimsLoaded)
        FatalError(" %s(%d) : please call init_anims () first", SOURCE, 499);
    FreeImages(g_imageList);
    ClearImageList();
    AddAnimationImages(g_menuAnims, g_paletteAnims);
    if (LoadImages(ResolvePath(g_imagePath, "rc.img"), ResolvePath(g_indexPath, "rc.ind"), g_imageList))
    {
        FreeImages(g_imageList);
        return ERROR_MEMORY;
    }
    return 0;
}

// FUNCTION: SPEL 0x00441ef0
int FreePaletteMenuAnims()
{
    if (!g_areMenuAnimsLoaded)
        FatalError(" %s(%d) : please call init_anims () first", SOURCE, 514);
    ClearImageList();
    AddAnimationImages(g_menuAnims, g_paletteAnims);
    FreeImages(g_imageList);
    return 0;
}

// FUNCTION: SPEL 0x00441f40
int StartMenuAnims()
{
    if (!g_areMenuAnimsLoaded)
        FatalError(" %s(%d) : please call init_anims () first", SOURCE, 524);
    FreeImages(g_imageList);
    ClearImageList();
    AddAnimationImages(g_menuAnims, g_colorAnims);
    if (LoadImages(ResolvePath(g_imagePath, "rc.img"), ResolvePath(g_indexPath, "rc.ind"), g_imageList))
    {
        FreeImages(g_imageList);
        return ERROR_MEMORY;
    }
    return 0;
}

// FUNCTION: SPEL 0x00441fd0
int FreeMenuAnims()
{
    if (!g_areMenuAnimsLoaded)
        FatalError(" %s(%d) : please call init_anims () first", SOURCE, 539);
    ClearImageList();
    AddAnimationImages(g_menuAnims, g_colorAnims);
    FreeImages(g_imageList);
    return 0;
}

// Nothing calls this one and the next three.
// FUNCTION: SPEL 0x00442020
int StartPaletteMenuAnims2()
{
    if (!g_areMenuAnimsLoaded)
        FatalError(" %s(%d) : please call init_anims () first", SOURCE, 549);
    FreeImages(g_imageList);
    ClearImageList();
    AddAnimationImages(g_menuAnims, g_paletteAnims2);
    if (LoadImages(ResolvePath(g_imagePath, "rc.img"), ResolvePath(g_indexPath, "rc.ind"), g_imageList))
    {
        FreeImages(g_imageList);
        return ERROR_MEMORY;
    }
    return 0;
}

// FUNCTION: SPEL 0x004420b0
int FreePaletteMenuAnims2()
{
    if (!g_areMenuAnimsLoaded)
        FatalError(" %s(%d) : please call init_anims () first", SOURCE, 564);
    ClearImageList();
    AddAnimationImages(g_menuAnims, g_paletteAnims2);
    FreeImages(g_imageList);
    return 0;
}

// FUNCTION: SPEL 0x00442100
int StartMenuAnims2()
{
    if (!g_areMenuAnimsLoaded)
        FatalError(" %s(%d) : please call init_anims () first", SOURCE, 574);
    FreeImages(g_imageList);
    ClearImageList();
    AddAnimationImages(g_menuAnims, g_colorAnims2);
    if (LoadImages(ResolvePath(g_imagePath, "rc.img"), ResolvePath(g_indexPath, "rc.ind"), g_imageList))
    {
        FreeImages(g_imageList);
        return ERROR_MEMORY;
    }
    return 0;
}

// FUNCTION: SPEL 0x00442190
int FreeMenuAnims2()
{
    if (!g_areMenuAnimsLoaded)
        FatalError(" %s(%d) : please call init_anims () first", SOURCE, 589);
    ClearImageList();
    AddAnimationImages(g_menuAnims, g_colorAnims2);
    FreeImages(g_imageList);
    return 0;
}
