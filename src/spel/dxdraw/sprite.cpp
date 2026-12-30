// The images and the animations. Original file: C:\libraries\dxdraw\Sprite.cpp. The functions before 0x499490
// lie between Ascii.cpp and it, and those from 0x499d40 between it and Hwinfo.cpp. The names are ours, except
// alloc_mem_images.
#include "sprite.h"

#include <stdio.h>
#include <stdlib.h>

#include "initlib.h"
#include "surface.h"

#define SOURCE "C:\\libraries\\dxdraw\\Sprite.cpp"

const int ERROR_MEMORY = 2000;

int AllocateAnimations(int count); // 0x00499430

// GLOBAL: SPEL 0x0050d388
int g_animationCount = -1;

// GLOBAL: SPEL 0x0050d38c
int g_imageCount = -1;

// GLOBAL: SPEL 0x00590844
Animation* g_animations = 0;

// GLOBAL: SPEL 0x00590848
int g_animationsAreReady = 0;

// GLOBAL: SPEL 0x00590860
Image* g_images = 0;

// GLOBAL: SPEL 0x00590868
int g_imagesAreReady = 0;

// GLOBAL: SPEL 0x0059086c
int g_imagesAreLoaded = 0;

// The list ends with -1. The program keeps its own copy.
// FUNCTION: SPEL 0x00499390
int SetAnimations(const Animation* animations)
{
    int count = 0;
    while (animations[count].m_unk0x04 != -1 && animations[count].m_frameCount != -1)
        count++;
    g_animationCount = count;
    if (AllocateAnimations(count))
        return ERROR_MEMORY;
    for (int i = 0; i < g_animationCount; i++)
    {
        g_animations[i].m_frameCount = animations[i].m_frameCount;
        g_animations[i].m_unk0x04 = animations[i].m_unk0x04;
        g_animations[i].m_frames = animations[i].m_frames;
    }
    g_animationsAreReady = 1;
    return 0;
}

// FUNCTION: SPEL 0x00499430
int AllocateAnimations(int count)
{
    g_animationCount = count;
    g_animations = (Animation*)LocalAlloc(LPTR, count * sizeof(Animation));
    if (!g_animations)
        return ERROR_MEMORY;
    for (int i = 0; i < count; i++)
    {
        g_animations[i].m_frames = 0;
        g_animations[i].m_unk0x04 = 0;
        g_animations[i].m_frameCount = 0;
    }
    return 0;
}

// FUNCTION: SPEL 0x00499490
int alloc_mem_images(int count, int allocType)
{
    if (count <= 0)
        return ERROR_MEMORY;
    g_imageCount = count;
    g_images = (Image*)LocalAlloc(LPTR, count * sizeof(Image));
    if (!g_images)
        return ERROR_MEMORY;
    switch (allocType)
    {
    case IMAGE_SURFACE:
    case IMAGE_MEMORY:
        break;
    default:
        FatalError(" %s(%d) : alloc_mem_images : unkown alloc type %d\n", SOURCE, 226, allocType);
        break;
    }
    for (int i = 0; i < g_imageCount; i++)
    {
        g_images[i].m_pixels = 0;
        g_images[i].m_allocType = allocType;
        g_images[i].m_isAllocated = 0;
    }
    g_imagesAreReady = 1;
    return 0;
}

// The pixels come from LocalAlloc, but the original gives them back with free.
// FUNCTION: SPEL 0x00499750
int FreeImage(int index)
{
    if (index < 0 || index >= g_imageCount)
        FatalError(" %s(%d) : index out of mem_image array failure %d\n", SOURCE, 346, index);
    switch (g_images[index].m_allocType)
    {
    case IMAGE_MEMORY:
        if (g_images[index].m_isAllocated)
        {
            g_images[index].m_isAllocated = 0;
            free(g_images[index].m_pixels);
        }
        break;
    case IMAGE_SURFACE:
        if (g_images[index].m_isAllocated)
        {
            g_images[index].m_isAllocated = 0;
            g_images[index].m_surface->Release();
        }
        break;
    default:
        FatalError(" %s(%d) : illegal alloc type %d for mem image #%d\n", SOURCE, 363, g_images[index].m_allocType,
                   index);
        break;
    }
    return 0;
}

// FUNCTION: SPEL 0x00499810
int LockImage(int index, int* pitch)
{
    if (index < 0 || index >= g_imageCount)
        FatalError(" %s(%d) : index out of mem_image array failure %d\n", SOURCE, 404, index);
    if (g_images[index].m_allocType == IMAGE_SURFACE)
        g_images[index].m_pixels = LockSurface(g_images[index].m_surface, pitch);
    else
        *pitch = g_images[index].m_width;
    return 0;
}

// FUNCTION: SPEL 0x00499880
int UnlockImage(int index)
{
    if (index < 0 || index >= g_imageCount)
        FatalError(" %s(%d) : index out of mem_image array failure %d\n", SOURCE, 427, index);
    if (g_images[index].m_allocType == IMAGE_SURFACE)
        UnlockSurface(g_images[index].m_surface, g_images[index].m_pixels);
    return 0;
}

// The list ends with -1.
// FUNCTION: SPEL 0x00499d40
int FreeImages(const int* list)
{
    if (!g_imagesAreLoaded)
        return 0;
    while (*list >= 0)
    {
        FreeImage(*list);
        list++;
    }
    return 0;
}

// FUNCTION: SPEL 0x00499d70
int FreeAllImages()
{
    if (!g_imagesAreLoaded)
        return 0;
    for (int i = 0; i < g_imageCount; i++)
        FreeImage(i);
    return 0;
}
