// The materials. Original file: C:\libraries\dx3d\Material.cpp. The names are ours, except T_ARRAY.
#define ARRAY_CHECKS

#include "material.h"

#include "../dxdraw/initlib.h"
#include "d3dev.h"
#include "d3dlib.h"
#include "d3dutils.h"

#define SOURCE "C:\\libraries\\dx3d\\Material.cpp"

int AddMaterial(); // 0x0048d600

// GLOBAL: SPEL 0x0058b248
// g_materials
T_ARRAY<Material*> g_materials("material_ptr", "material_t");

// GLOBAL: SPEL 0x00509b08
int g_defaultMaterial = -1;

// GLOBAL: SPEL 0x00509b0c
int g_fogMaterial = -1;

// FUNCTION: SPEL 0x0048d260
void InitMaterials(int count)
{
    g_materials.Allocate(count);
    g_defaultMaterial = AddMaterial();
    g_fogMaterial = AddMaterial();
    g_materials.GetData(g_defaultMaterial, SOURCE, 24);
    g_d3dDevice.SetMaterial(g_defaultMaterial);
}

// FUNCTION: SPEL 0x0048d500
void CloseMaterials()
{
    g_materials.Delete();
}

// FUNCTION: SPEL 0x0048d560
int GetFreeMaterial()
{
    return g_materials.New();
}

// FUNCTION: SPEL 0x0048d600
int AddMaterial()
{
    int material = GetFreeMaterial();
    Material* data = new Material;
    g_materials.GetData(material, SOURCE, 110) = data;
    g_materials.GetData(material, SOURCE, 111)->SetAmbient(g_colorWhite);
    g_materials.GetData(material, SOURCE, 112)->SetDiffuse(g_colorWhite);
    g_materials.GetData(material, SOURCE, 113)->Update();
    return material;
}

// FUNCTION: SPEL 0x0048d880
Material::Material()
{
    m_unk0x64 = 4;
    m_isAutomatic = 1;
    m_material = 0;
    m_texture = -1;
    m_isChanged = 0;
    memset(&m_data, 0, sizeof(m_data));
    m_data.dwSize = sizeof(m_data);
    m_data.diffuse.r = 1.0f;
    m_data.diffuse.g = 1.0f;
    m_data.diffuse.b = 1.0f;
    m_data.ambient.r = 1.0f;
    m_data.ambient.g = 1.0f;
    m_data.ambient.b = 1.0f;
    m_data.dwRampSize = 16;
    int error = g_direct3d->CreateMaterial(&m_material, 0);
    if (error)
        FatalError(" %s(%d) : error creating material %s\n", SOURCE, 154, GetDirect3DError(error));
    error = m_material->SetMaterial(&m_data);
    if (error)
        FatalError(" %s(%d) : error setting material %s\n", SOURCE, 157, GetDirect3DError(error));
    IDirect3DDevice2* device = g_d3dDevice.m_device;
    error = m_material->GetHandle(device, &m_handle);
    if (error)
        FatalError(" %s(%d) : error getting material handle %s\n", SOURCE, 160, GetDirect3DError(error));
    m_isChanged = 0;
    m_material->SetMaterial(&m_data);
}

// TEMPLATE: SPEL 0x00483590
// T_ARRAY<Material *>::GetData
