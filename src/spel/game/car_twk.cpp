// The menus to tweak the cars while the game runs: the player's car (PHYSn.DAT) and those of the
// computer (CARSn.DAT). Original file: RED\Game\prog\car_twk.cpp. The ones before 0x00421f70 lie
// between car_trailer.cpp and it, so for these the file is a guess. The names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x00519c3d
// _Ios_init

// GLOBAL: SPEL 0x00519c3c
// _Wios_init

#include <windows.h>
#include <stdio.h>

#include "../davisupportlib/format.h"
#include "../dxdraw/font.h"
#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "car_data.h"
#include "plr_car.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\car_twk.cpp"

// The car that F12 copies the player's car to.
// GLOBAL: SPEL 0x004f4a54
int g_copyCar = 9;

// The computer's car that is being tweaked.
// GLOBAL: SPEL 0x00519c40
int g_tweakedCar = 0;

// FUNCTION: SPEL 0x00420d20
void ClearMenu()
{
    for (int y = 10; y <= 270; y += 20)
        PrintText(0, 10, y, "                                                              ");
}

// FUNCTION: SPEL 0x00420d50
void WaitForRelease(int key)
{
    while (IsKeyDown(key))
        ;
}

// FUNCTION: SPEL 0x00420d80
void ClearLines()
{
    for (int y = 0; y < 400; y += 20)
        PrintText(0, 0, y,
                  "                                                                                    ");
}

// Plus and minus change the value, R makes it 0.
// FUNCTION: SPEL 0x00420db0
void TweakValue(float* value, float up, float down, const char* title, const char* name)
{
    WaitForRelease(VK_SPACE);
    ClearLines();
    PrintText(0, 0, 0, "%s", title);
    while (!IsKeyDown(VK_ESCAPE))
    {
        PrintText(0, 0, 40, "%s: %f", name, *value);
        if (IsKeyDown(VK_ADD))
        {
            *value += up;
            WaitForRelease(VK_ADD);
        }
        if (IsKeyDown(VK_SUBTRACT))
        {
            *value -= down;
            WaitForRelease(VK_SUBTRACT);
        }
        if (IsKeyDown('R'))
        {
            *value = 0.0f;
            WaitForRelease('R');
        }
    }
    WaitForRelease(VK_ESCAPE);
}

// Gives the item of a menu that the player chooses with the space bar, or -1.
// FUNCTION: SPEL 0x00420e90
int ChooseItem(int count)
{
    int y = 40;
    int item = 0;
    PrintText(0, 0, y, ">");
    while (!IsKeyDown(VK_SPACE))
    {
        if (IsKeyDown(VK_UP))
        {
            PrintText(0, 0, y, "  ");
            item--;
            y -= 20;
            if (item < 0)
            {
                item = count - 1;
                y = item * 20 + 40;
            }
            PrintText(0, 0, y, ">");
            WaitForRelease(VK_UP);
        }
        if (IsKeyDown(VK_DOWN))
        {
            PrintText(0, 0, y, "  ");
            item++;
            y += 20;
            if (item >= count)
            {
                item = 0;
                y = 40;
            }
            PrintText(0, 0, y, ">");
            WaitForRelease(VK_DOWN);
        }
        if (IsKeyDown(VK_ESCAPE))
        {
            WaitForRelease(VK_ESCAPE);
            return -1;
        }
    }
    WaitForRelease(VK_SPACE);
    return item;
}

// FUNCTION: SPEL 0x00420fa0
void PrintCarMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Car Characteristics Menu");
    PrintText(0, 20, 40, "- Car weight");
    PrintText(0, 20, 60, "- Weight share front");
    PrintText(0, 20, 80, "- Weight share rear");
    PrintText(0, 20, 100, "- Wheel radius");
    PrintText(0, 20, 120, "- Distance front->CG");
    PrintText(0, 20, 140, "- Distance rear->CG");
    PrintText(0, 20, 160, "- Air surface");
    PrintText(0, 20, 180, "- Max steer angle");
    PrintText(0, 20, 200, "- Max brake force");
    PrintText(0, 0, 240, "Escape to leave menu");
}

// FUNCTION: SPEL 0x00421070
void CarMenu()
{
    PrintCarMenu();
    int item;
    while ((item = ChooseItem(9)) >= 0)
    {
        switch (item)
        {
        case 0:
            TweakValue(&g_carData[g_playerCar].m_weight, 50.0f, 50.0f,
                       "Adjust car weight", "Current weight");
            break;
        case 1:
            TweakValue(&g_carData[g_playerCar].m_frontShare, 0.05f, 0.05f,
                       "Adjust car weight share front", "Current share value");
            break;
        case 2:
            TweakValue(&g_carData[g_playerCar].m_rearShare, 0.05f, 0.05f,
                       "Adjust car weight share rear", "Current share value");
            break;
        case 3:
            TweakValue(&g_carData[g_playerCar].m_wheelRadius, 0.01f, 0.01f,
                       "Adjust wheel radius", "Current wheel radius");
            break;
        case 4:
            TweakValue(&g_carData[g_playerCar].m_frontDistance, 0.05f, 0.05f,
                       "Adjust distance GC->front wheels", "Current distance");
            break;
        case 5:
            TweakValue(&g_carData[g_playerCar].m_rearDistance, 0.05f, 0.05f,
                       "Adjust distance GC->rear wheels", "Current distance");
            break;
        case 6:
            TweakValue(&g_carData[g_playerCar].m_airSurface, 0.1f, 0.1f,
                       "Adjust surface exposed to air friction", "Current surface");
            break;
        case 7:
            TweakValue(&g_carData[g_playerCar].m_maxSteerAngle, 0.005f, 0.005f,
                       "Adjust maximum steering angle", "Current angle");
            break;
        case 8:
            TweakValue(&g_carData[g_playerCar].m_maxBrakeForce, 250.0f, 250.0f,
                       "Adjust maximum brake force", "Current force");
            break;
        }
        PrintCarMenu();
    }
}

// FUNCTION: SPEL 0x00421270
void PrintGearMenu()
{
    ClearLines();
    if (g_gearboxLevel)
        PrintText(0, 0, 0, "Transmission menu for upgraded gearbox");
    else
        PrintText(0, 0, 0, "Transmission menu for default gearbox");
    PrintText(0, 20, 40, "- Gear 1:  %f", g_carData[g_playerCar].m_gears[g_gearboxLevel][0]);
    PrintText(0, 20, 60, "- Gear 2:  %f", g_carData[g_playerCar].m_gears[g_gearboxLevel][1]);
    PrintText(0, 20, 80, "- Gear 3:  %f", g_carData[g_playerCar].m_gears[g_gearboxLevel][2]);
    PrintText(0, 20, 100, "- Gear 4:  %f", g_carData[g_playerCar].m_gears[g_gearboxLevel][3]);
    PrintText(0, 20, 120, "- Gear 5:  %f", g_carData[g_playerCar].m_gears[g_gearboxLevel][4]);
    PrintText(0, 20, 140, "- Gear 6:  %f", g_carData[g_playerCar].m_gears[g_gearboxLevel][5]);
    PrintText(0, 0, 40, ">");
    PrintText(0, 0, 180, "Escape to leave menu");
}

// FUNCTION: SPEL 0x004213f0
void GearMenu()
{
    int y = 40;
    int item = 0;
    PrintGearMenu();
    while (!IsKeyDown(VK_ESCAPE))
    {
        if (IsKeyDown(VK_UP))
        {
            PrintText(0, 0, y, "  ");
            y -= 20;
            item--;
            if (y < 40)
            {
                y = 140;
                item = 5;
            }
            PrintText(0, 0, y, ">");
            WaitForRelease(VK_UP);
        }
        if (IsKeyDown(VK_DOWN))
        {
            PrintText(0, 0, y, "  ");
            y += 20;
            item++;
            if (y > 140)
            {
                y = 40;
                item = 0;
            }
            PrintText(0, 0, y, ">");
            WaitForRelease(VK_DOWN);
        }
        if (IsKeyDown(VK_LEFT))
        {
            g_carData[g_playerCar].m_gears[g_gearboxLevel][item] -= 0.1f;
            if (g_carData[g_playerCar].m_gears[g_gearboxLevel][item] < 0.0f)
                g_carData[g_playerCar].m_gears[g_gearboxLevel][item] = 0.0f;
            PrintText(0, 20, item * 20 + 40, "- Gear %d:  %f", item + 1,
                      g_carData[g_playerCar].m_gears[g_gearboxLevel][item]);
            WaitForRelease(VK_LEFT);
        }
        if (IsKeyDown(VK_RIGHT))
        {
            g_carData[g_playerCar].m_gears[g_gearboxLevel][item] += 0.1f;
            PrintText(0, 20, item * 20 + 40, "- Gear %d:  %f", item + 1,
                      g_carData[g_playerCar].m_gears[g_gearboxLevel][item]);
            WaitForRelease(VK_RIGHT);
        }
        if (IsKeyDown('R'))
        {
            g_carData[g_playerCar].m_gears[g_gearboxLevel][item] = 0.0f;
            PrintText(0, 20, item * 20 + 40, "- Gear %d:  %f", item + 1,
                      g_carData[g_playerCar].m_gears[g_gearboxLevel][item]);
            WaitForRelease('R');
        }
    }
    WaitForRelease(VK_ESCAPE);
}

// FUNCTION: SPEL 0x00421600
void PrintEngineMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Engine menu");
    PrintText(0, 20, 40, "- Engine power parameter A");
    PrintText(0, 20, 60, "- Engine power parameter B");
    PrintText(0, 20, 80, "- Engine power parameter C");
    PrintText(0, 20, 100, "- Gearbox transmissions");
    PrintText(0, 20, 120, "- Maximum RPM per gear");
    PrintText(0, 0, 160, "Escape to leave menu");
}

// FUNCTION: SPEL 0x00421680
void EngineMenu()
{
    PrintEngineMenu();
    int item;
    while ((item = ChooseItem(5)) >= 0)
    {
        switch (item)
        {
        case 0:
            TweakValue(&g_carData[g_playerCar].m_engineA[g_engineLevel], 0.000001f, 0.000001f,
                       "Parameter A: max power", "Current value");
            break;
        case 1:
            TweakValue(&g_carData[g_playerCar].m_engineB[g_engineLevel], 0.005f, 0.005f,
                       "Parameter B: peak position", "Current value");
            break;
        case 2:
            TweakValue(&g_carData[g_playerCar].m_engineC[g_engineLevel], 5.0f, 5.0f,
                       "Parameter C: default force", "Current value");
            break;
        case 3:
            GearMenu();
            break;
        case 4:
            TweakValue(&g_carData[g_playerCar].m_maxRpm[g_engineLevel], 100.0f, 100.0f,
                       "Maximum RPM in gear", "Current maximum");
            break;
        }
        PrintEngineMenu();
    }
}

// FUNCTION: SPEL 0x004217b0
void PrintFrontTyreMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Front tire menu");
    PrintText(0, 20, 40, "- Magic Formula II Parameter A");
    PrintText(0, 20, 60, "- Magic Formula II Parameter B");
    PrintText(0, 20, 80, "- Magic Formula II Parameter C");
    PrintText(0, 20, 100, "- Friction factor");
    PrintText(0, 20, 140, "Escape to leave menu");
}

// FUNCTION: SPEL 0x00421820
void PrintRearTyreMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Rear tire menu");
    PrintText(0, 20, 40, "- Magic Formula II Parameter A");
    PrintText(0, 20, 60, "- Magic Formula II Parameter B");
    PrintText(0, 20, 80, "- Magic Formula II Parameter C");
    PrintText(0, 20, 100, "- Friction factor");
    PrintText(0, 20, 140, "Escape to leave menu");
}

// FUNCTION: SPEL 0x00421890
void FrontTyreMenu()
{
    PrintFrontTyreMenu();
    int item;
    while ((item = ChooseItem(4)) >= 0)
    {
        switch (item)
        {
        case 0:
            TweakValue(&g_carData[g_playerCar].m_frontTyreA[g_tyreLevel], 1.0f, 1.0f,
                       "Parameter A: steepness", "Current value");
            break;
        case 1:
            TweakValue(&g_carData[g_playerCar].m_frontTyreB[g_tyreLevel], 0.5f, 0.5f,
                       "Parameter B: fall off", "Current value");
            break;
        case 2:
            TweakValue(&g_carData[g_playerCar].m_frontTyreC[g_tyreLevel], 0.5f, 0.5f,
                       "Parameter C: fall off moment", "Current value");
            break;
        case 3:
            TweakValue(&g_carData[g_playerCar].m_tyreFriction[g_tyreLevel], 0.005f, 0.005f,
                       "Friction factor of tires", "Current factor");
            break;
        }
        PrintFrontTyreMenu();
    }
}

// FUNCTION: SPEL 0x004219b0
void RearTyreMenu()
{
    PrintRearTyreMenu();
    int item;
    while ((item = ChooseItem(4)) >= 0)
    {
        switch (item)
        {
        case 0:
            TweakValue(&g_carData[g_playerCar].m_rearTyreA[g_tyreLevel], 1.0f, 1.0f,
                       "Parameter A: steepness", "Current value");
            break;
        case 1:
            TweakValue(&g_carData[g_playerCar].m_rearTyreB[g_tyreLevel], 0.5f, 0.5f,
                       "Parameter B: fall off", "Current value");
            break;
        case 2:
            TweakValue(&g_carData[g_playerCar].m_rearTyreC[g_tyreLevel], 0.5f, 0.5f,
                       "Parameter C: fall off moment", "Current value");
            break;
        case 3:
            TweakValue(&g_carData[g_playerCar].m_tyreFriction[g_tyreLevel], 0.005f, 0.005f,
                       "Friction factor of tires", "Current factor");
            break;
        }
        PrintRearTyreMenu();
    }
}

// FUNCTION: SPEL 0x00421ad0
void PrintSettingsMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Tweak settings menu");
    PrintText(0, 20, 40, "- Upgrade motor");
    PrintText(0, 200, 40, "%d  ", g_engineLevel);
    PrintText(0, 20, 60, "- Upgrade gearbox");
    PrintText(0, 200, 60, "%d  ", g_gearboxLevel);
    PrintText(0, 20, 80, "- Tires");
    PrintText(0, 200, 80, "%d  ", g_tyreLevel);
    PrintText(0, 20, 100, "- Player car");
    PrintText(0, 200, 100, "%d", g_playerCar);
    PrintText(0, 20, 120, "- Copy current to car(F12!!]");
    PrintText(0, 200, 120, "%d", g_copyCar);
    PrintText(0, 0, 160, "Escape to leave menu");
}

// FUNCTION: SPEL 0x00421be0
void SettingsMenu()
{
    int y = 40;
    int item = 0;
    ClearLines();
    PrintSettingsMenu();
    PrintText(0, 0, y, ">");
    while (!IsKeyDown(VK_ESCAPE))
    {
        if (IsKeyDown(VK_UP))
        {
            PrintText(0, 0, y, "  ");
            y -= 20;
            item--;
            if (y < 40)
            {
                y = 100;
                item = 3;
            }
            PrintText(0, 0, y, ">");
            WaitForRelease(VK_UP);
        }
        if (IsKeyDown(VK_DOWN))
        {
            PrintText(0, 0, y, "  ");
            y += 20;
            item++;
            if (y > 100)
            {
                y = 40;
                item = 0;
            }
            PrintText(0, 0, y, ">");
            WaitForRelease(VK_DOWN);
        }
        if (IsKeyDown(VK_SPACE))
        {
            switch (item)
            {
            case 0:
                g_engineLevel = (g_engineLevel + 1) % 3;
                PrintText(0, 200, 40, "%d", g_engineLevel);
                break;
            case 1:
                g_gearboxLevel = (g_gearboxLevel + 1) % 3;
                PrintText(0, 200, 60, "%d", g_gearboxLevel);
                break;
            case 2:
                g_tyreLevel = (g_tyreLevel + 1) % 3;
                PrintText(0, 200, 80, "%d", g_tyreLevel);
                break;
            }
            WaitForRelease(VK_SPACE);
        }
        if (IsKeyDown(VK_LEFT))
        {
            g_playerCar--;
            if (g_playerCar < 0)
                g_playerCar = 0;
            WaitForRelease(VK_LEFT);
            PrintText(0, 200, 100, "%d", g_playerCar);
        }
        if (IsKeyDown(VK_RIGHT))
        {
            g_playerCar++;
            if (g_playerCar > 10)
                g_playerCar = 10;
            WaitForRelease(VK_RIGHT);
            PrintText(0, 200, 100, "%d", g_playerCar);
        }
        if (IsKeyDown(VK_NEXT))
        {
            g_copyCar--;
            if (g_copyCar < 0)
                g_copyCar = 0;
            WaitForRelease(VK_NEXT);
            PrintText(0, 200, 120, "%d", g_copyCar);
        }
        if (IsKeyDown(VK_PRIOR))
        {
            g_copyCar++;
            if (g_copyCar > 10)
                g_copyCar = 10;
            WaitForRelease(VK_PRIOR);
            PrintText(0, 200, 120, "%d", g_copyCar);
        }
        if (IsKeyDown(VK_F12))
            g_carData[g_copyCar] = g_carData[g_playerCar];
    }
    WaitForRelease(VK_ESCAPE);
}

// FUNCTION: SPEL 0x00421ec0
void PrintPlayerMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Physics Tweak Menu");
    PrintText(0, 20, 40, "- Save and leave");
    PrintText(0, 20, 60, "- Just leave");
    PrintText(0, 20, 80, "- Tweak settings");
    PrintText(0, 20, 100, "- Car characteristics");
    PrintText(0, 20, 120, "- Engine characteristics");
    PrintText(0, 20, 140, "- Front tire characteristics");
    PrintText(0, 20, 160, "- Rear tire characteristics");
    PrintText(0, 20, 180, "- Suspension characteristics");
}

// The menu of the player's car. The suspension has no menu.
// FUNCTION: SPEL 0x00421f70
void TweakPlayer()
{
    std::string fileName;
    PrintPlayerMenu();
    while (IsKeyDown('C') || IsKeyDown(VK_CONTROL) || IsKeyDown(VK_SPACE))
        ;
    int item;
    while ((item = ChooseItem(8)) > 1)
    {
        switch (item)
        {
        case 2:
            SettingsMenu();
            break;
        case 3:
            CarMenu();
            break;
        case 4:
            EngineMenu();
            break;
        case 5:
            FrontTyreMenu();
            break;
        case 6:
            RearTyreMenu();
            break;
        }
        PrintPlayerMenu();
    }
    if (item == 0)
    {
        fileName = FormatString("PHYS%d.DAT", g_league);
        FILE* file = fopen(fileName.c_str(), "wb");
        if (!file)
            FatalError("(%s):%d Could not save %s file", SOURCE, 740, fileName.c_str());
        fwrite(g_carData, sizeof(CarData), CAR_COUNT, file);
        fclose(file);
    }
}

// FUNCTION: SPEL 0x00422140
void ChooseRacer()
{
    ClearLines();
    PrintText(0, 0, 0, "Select Racer");
    PrintText(0, 0, 40, "Current racer: %d", g_tweakedCar + 1);
    while (!IsKeyDown(VK_ESCAPE))
    {
        if (IsKeyDown(VK_ADD))
        {
            if (g_tweakedCar < CAR_COUNT - 1)
                g_tweakedCar++;
            PrintText(0, 0, 40, "Current racer: %d   ", g_tweakedCar + 1);
            WaitForRelease(VK_ADD);
        }
        if (IsKeyDown(VK_SUBTRACT))
        {
            if (g_tweakedCar > 0)
                g_tweakedCar--;
            PrintText(0, 0, 40, "Current racer: %d   ", g_tweakedCar + 1);
            WaitForRelease(VK_SUBTRACT);
        }
    }
    WaitForRelease(VK_ESCAPE);
}

// FUNCTION: SPEL 0x00422210
void TweakSteerSpeed()
{
    ClearLines();
    TweakValue(&g_aiCarData[g_tweakedCar].m_steerSpeed, 0.5f, 0.5f, "Steer Speed",
               "Current steer speed");
}

// FUNCTION: SPEL 0x00422250
void TweakFriction()
{
    ClearLines();
    TweakValue(&g_aiCarData[g_tweakedCar].m_friction, 0.5f, 0.5f, "Friction",
               "Current friction");
}

// FUNCTION: SPEL 0x00422290
void TweakBrakePower()
{
    ClearLines();
    TweakValue(&g_aiCarData[g_tweakedCar].m_brakePower, 0.05f, 0.05f, "Brake power",
               "Current brake power");
}

// FUNCTION: SPEL 0x004222d0
void TweakGearUp()
{
    ClearLines();
    TweakValue(&g_aiCarData[g_tweakedCar].m_gearUp, 0.1f, 0.1f, "Gear up moment",
               "Current value");
}

// FUNCTION: SPEL 0x00422310
void TweakGearDown()
{
    ClearLines();
    TweakValue(&g_aiCarData[g_tweakedCar].m_gearDown, 0.1f, 0.1f, "Gear down moment",
               "Current value");
}

// FUNCTION: SPEL 0x00422350
void PrintSpeedMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Racer Speed Tweak Menu");
    PrintText(0, 20, 40, "Max speed gear 1: %f", g_aiCarData[g_tweakedCar].m_maxSpeed[1][0]);
    PrintText(0, 20, 60, "Max speed gear 2: %f", g_aiCarData[g_tweakedCar].m_maxSpeed[1][1]);
    PrintText(0, 20, 80, "Max speed gear 3: %f", g_aiCarData[g_tweakedCar].m_maxSpeed[1][2]);
    PrintText(0, 20, 100, "Max speed gear 4: %f", g_aiCarData[g_tweakedCar].m_maxSpeed[1][3]);
    PrintText(0, 20, 120, "Max speed gear 5: %f", g_aiCarData[g_tweakedCar].m_maxSpeed[1][4]);
    PrintText(0, 20, 140, "Max speed gear 6: %f", g_aiCarData[g_tweakedCar].m_maxSpeed[1][5]);
}

// FUNCTION: SPEL 0x00422470
void SpeedMenu()
{
    int item = 0;
    PrintSpeedMenu();
    PrintText(0, 0, 40, ">");
    while (!IsKeyDown(VK_ESCAPE))
    {
        if (IsKeyDown(VK_ADD))
        {
            g_aiCarData[g_tweakedCar].m_maxSpeed[1][item] += 1.0f;
            PrintText(0, 20, item * 20 + 40, "Max speed gear %d: %f", item + 1,
                      g_aiCarData[g_tweakedCar].m_maxSpeed[1][item]);
            WaitForRelease(VK_ADD);
        }
        if (IsKeyDown(VK_SUBTRACT))
        {
            g_aiCarData[g_tweakedCar].m_maxSpeed[1][item] -= 1.0f;
            PrintText(0, 20, item * 20 + 40, "Max speed gear %d: %f", item + 1,
                      g_aiCarData[g_tweakedCar].m_maxSpeed[1][item]);
            WaitForRelease(VK_SUBTRACT);
        }
        if (IsKeyDown(VK_LEFT))
        {
            g_aiCarData[g_tweakedCar].m_maxSpeed[1][item] -= 10.0f;
            PrintText(0, 20, item * 20 + 40, "Max speed gear %d: %f", item + 1,
                      g_aiCarData[g_tweakedCar].m_maxSpeed[1][item]);
            WaitForRelease(VK_LEFT);
        }
        if (IsKeyDown(VK_RIGHT))
        {
            g_aiCarData[g_tweakedCar].m_maxSpeed[1][item] += 10.0f;
            PrintText(0, 20, item * 20 + 40, "Max speed gear %d: %f", item + 1,
                      g_aiCarData[g_tweakedCar].m_maxSpeed[1][item]);
            WaitForRelease(VK_RIGHT);
        }
        if (IsKeyDown(VK_UP))
        {
            PrintText(0, 0, item * 20 + 40, "  ");
            if (item == 0)
                item = 5;
            else
                item--;
            PrintText(0, 0, item * 20 + 40, ">");
            WaitForRelease(VK_UP);
        }
        if (IsKeyDown(VK_DOWN))
        {
            PrintText(0, 0, item * 20 + 40, "  ");
            if (item == 5)
                item = 0;
            else
                item++;
            PrintText(0, 0, item * 20 + 40, ">");
            WaitForRelease(VK_DOWN);
        }
    }
    WaitForRelease(VK_ESCAPE);
}

// FUNCTION: SPEL 0x004226d0
void PrintAccelerationMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Racer Acceleration Menu");
    PrintText(0, 20, 40, "Acceleration gear 1: %f", g_aiCarData[g_tweakedCar].m_acceleration[1][0]);
    PrintText(0, 20, 60, "Acceleration gear 2: %f", g_aiCarData[g_tweakedCar].m_acceleration[1][1]);
    PrintText(0, 20, 80, "Acceleration gear 3: %f", g_aiCarData[g_tweakedCar].m_acceleration[1][2]);
    PrintText(0, 20, 100, "Acceleration gear 4: %f", g_aiCarData[g_tweakedCar].m_acceleration[1][3]);
    PrintText(0, 20, 120, "Acceleration gear 5: %f", g_aiCarData[g_tweakedCar].m_acceleration[1][4]);
    PrintText(0, 20, 140, "Acceleration gear 6: %f", g_aiCarData[g_tweakedCar].m_acceleration[1][5]);
}

// FUNCTION: SPEL 0x004227f0
void AccelerationMenu()
{
    int item = 0;
    PrintAccelerationMenu();
    PrintText(0, 0, 40, ">");
    while (!IsKeyDown(VK_ESCAPE))
    {
        if (IsKeyDown(VK_ADD))
        {
            g_aiCarData[g_tweakedCar].m_acceleration[1][item] += 0.01f;
            PrintText(0, 20, item * 20 + 40, "Acceleration gear %d: %f", item + 1,
                      g_aiCarData[g_tweakedCar].m_acceleration[1][item]);
            WaitForRelease(VK_ADD);
        }
        if (IsKeyDown(VK_SUBTRACT))
        {
            g_aiCarData[g_tweakedCar].m_acceleration[1][item] -= 0.01f;
            PrintText(0, 20, item * 20 + 40, "Acceleration gear %d: %f", item + 1,
                      g_aiCarData[g_tweakedCar].m_acceleration[1][item]);
            WaitForRelease(VK_SUBTRACT);
        }
        if (IsKeyDown(VK_UP))
        {
            PrintText(0, 0, item * 20 + 40, "  ");
            if (item == 0)
                item = 5;
            else
                item--;
            PrintText(0, 0, item * 20 + 40, ">");
            WaitForRelease(VK_UP);
        }
        if (IsKeyDown(VK_DOWN))
        {
            PrintText(0, 0, item * 20 + 40, "  ");
            if (item == 5)
                item = 0;
            else
                item++;
            PrintText(0, 0, item * 20 + 40, ">");
            WaitForRelease(VK_DOWN);
        }
    }
    WaitForRelease(VK_ESCAPE);
}

// FUNCTION: SPEL 0x004229a0
void IncreaseSpeed()
{
    for (int car = 0; car < CAR_COUNT; car++)
        for (int gear = 0; gear < 6; gear++)
            g_aiCarData[car].m_maxSpeed[1][gear] *= 1.05f;
}

// FUNCTION: SPEL 0x004229d0
void DecreaseSpeed()
{
    for (int car = 0; car < CAR_COUNT; car++)
        for (int gear = 0; gear < 6; gear++)
            g_aiCarData[car].m_maxSpeed[1][gear] *= 0.95f;
}

// FUNCTION: SPEL 0x00422a00
void PrintRacerMenu()
{
    ClearLines();
    PrintText(0, 0, 0, "Racer Tweak Menu");
    PrintText(0, 20, 40, "Select racer");
    PrintText(0, 20, 60, "Steer speed");
    PrintText(0, 20, 80, "Friction power");
    PrintText(0, 20, 100, "Brake power");
    PrintText(0, 20, 120, "Gear up value");
    PrintText(0, 20, 140, "Gear down value");
    PrintText(0, 20, 160, "Maximum speed per gear");
    PrintText(0, 20, 180, "Acceleration per gear");
    PrintText(0, 20, 200, "Increase speed 5%");
    PrintText(0, 20, 220, "Decrease speed 5%");
    PrintText(0, 20, 240, "Resume game");
    PrintText(0, 20, 260, "Save and resume game");
}

// The menu of the computer's cars.
// FUNCTION: SPEL 0x00422b00
void TweakRacers()
{
    std::string fileName;
    PrintRacerMenu();
    while (IsKeyDown('R') || IsKeyDown(VK_CONTROL) || IsKeyDown(VK_SPACE))
        ;
    int item;
    while ((item = ChooseItem(12)) < 11)
    {
        switch (item)
        {
        case 0:
            ChooseRacer();
            break;
        case 1:
            TweakSteerSpeed();
            break;
        case 2:
            TweakFriction();
            break;
        case 3:
            TweakBrakePower();
            break;
        case 4:
            TweakGearUp();
            break;
        case 5:
            TweakGearDown();
            break;
        case 6:
            SpeedMenu();
            break;
        case 7:
            AccelerationMenu();
            break;
        case 8:
            IncreaseSpeed();
            break;
        case 9:
            DecreaseSpeed();
            break;
        case 10:
            return;
        }
        PrintRacerMenu();
    }
    if (item == 11)
    {
        fileName = FormatString("CARS%d.DAT", g_league);
        FILE* file = fopen(fileName.c_str(), "wb");
        if (!file)
            FatalError("(%s):%d Could not save %s file", SOURCE, 1199, fileName.c_str());
        fwrite(g_aiCarData, sizeof(AiCarData), CAR_COUNT, file);
        fclose(file);
    }
}

// SYNTHETIC: SPEL 0x00422d40
// $CRT_CPP_Initializer
