// The materials. Defined in material.cpp. The names are ours, except T_ARRAY.
#ifndef MATERIAL_H
#define MATERIAL_H

#include "texture.h"

// The original has inline functions for a material in material.inl.
class Material
{
public:
    Material(); // 0x0048d880

    // Gives Direct3D the data, when they were changed.
    // FUNCTION: SPEL 0x0042d190
    int Update()
    {
        if (IsChanged())
        {
            SetChanged(0);
            return m_material->SetMaterial(&m_data);
        }
        return 0;
    }

    int IsChanged() { return m_isChanged; }
    void SetChanged(int isChanged) { m_isChanged = isChanged; }
    int IsAutomatic() { return m_isAutomatic; }

    // The variable for the error is not used, but AddMaterial does not match without it.
    // FUNCTION: SPEL 0x00441130
    void SetAmbient(const Vector3& color)
    {
        m_data.ambient.r = color.x;
        m_data.ambient.g = color.y;
        m_data.ambient.b = color.z;
        SetChanged(1);
        if (IsAutomatic() == 1)
        {
            int error = Update();
        }
    }

    // FUNCTION: SPEL 0x004410f0
    void SetDiffuse(const Vector3& color)
    {
        m_data.diffuse.r = color.x;
        m_data.diffuse.g = color.y;
        m_data.diffuse.b = color.z;
        SetChanged(1);
        if (IsAutomatic() == 1)
        {
            int error = Update();
        }
    }

    int SetTextureHandle(D3DTEXTUREHANDLE handle)
    {
        m_data.hTexture = handle;
        m_isChanged = 1;
        if (m_isAutomatic == 1)
            return Update();
        return 0;
    }

    int SetTexture(int texture)
    {
        m_texture = texture;
        Texture& data = g_textures.GetData(texture, DX3D_DIRECTORY "material.inl", 192);
        D3DTEXTUREHANDLE handle = data.m_handle;
        return SetTextureHandle(handle);
    }

    // The color of the material in all light.
    void SetColor(const Vector3& color)
    {
        SetAmbient(color);
        SetDiffuse(color);
    }

    void SetBackground(int viewport); // in viewport.h

    D3DMATERIAL m_data;
    D3DMATERIALHANDLE m_handle;
    IDirect3DMaterial2* m_material;
    int m_isChanged;
    int m_isAutomatic; // a change is given to Direct3D at once
    int m_texture;
    int m_unk0x64;
};

extern T_ARRAY<Material*> g_materials; // 0x0058b248
extern int g_defaultMaterial;          // 0x00509b08
extern int g_fogMaterial;              // 0x00509b0c

void InitMaterials(int count); // 0x0048d260
void CloseMaterials();         // 0x0048d500

#endif
