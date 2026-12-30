// The menus to tweak the cars while the game runs: the player's car (PHYSn.DAT) and those of the
// computer (CARSn.DAT). Original file: RED\Game\prog\car_twk.cpp. The ones before 0x00421f70 lie
// between car_trailer.cpp and it, so for these the file is a guess. The names are ours.
#include <iostream>

// GLOBAL: SPEL 0x00519c3d
// _Ios_init

// GLOBAL: SPEL 0x00519c3c
// _Wios_init

#include <windows.h>
#include <stdio.h>

#include "../dxdraw/font.h"
#include "../dxdraw/inifile.h"
#include "car_data.h"
#include "plr_car.h"

// The car that F12 copies the player's car to.
// GLOBAL: SPEL 0x004f4a54
int g_copyCar = 9;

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
