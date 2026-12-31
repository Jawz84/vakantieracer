// The objects. Original file: RED\Engine\prog\obj_main.CPP. The names are ours.
#include <windows.h>

#include "../dxdraw/initlib.h"
#include "d3dev.h"
#include "mesh_list.h"
#include "object.h"
#include "object3d.h"

#define SOURCE "D:\\Work\\RED\\Engine\\prog\\obj_main.CPP"

const int ALPHA_OBJECT_COUNT = 200;

// What a mesh looks like when it is damaged. The messages of the program call it c_damage.
struct Damage
{
    char m_unk0x00[4];
    int m_levelCount;
};

struct Blend
{
    int m_source;
    int m_destination;
};

// The objects that are drawn after the others, because one can see through them.
class AlphaObjects
{
public:
    AlphaObjects()
    {
        memset(m_types, 0, sizeof(m_types));
        m_count = 0;
    }
    ~AlphaObjects() {}

    void Add(int type);
    void Draw();

    int m_types[ALPHA_OBJECT_COUNT];
    int m_count;
};

int CopyMesh(int mesh); // 0x004892a0

// The states for each m_shadeMode.
// GLOBAL: SPEL 0x00506fd8
Blend g_blends[4] = {
    {D3DBLEND_ONE, D3DBLEND_ZERO},
    {D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA},
    {D3DBLEND_ONE, D3DBLEND_INVSRCCOLOR},
    {D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA},
};

// GLOBAL: SPEL 0x00563a58
AlphaObjects g_alphaObjects;

// GLOBAL: SPEL 0x00563d80
// g_objectArray
T_ARRAY<Object> g_objectArray("main_objects", "c_obj_main");

// GLOBAL: SPEL 0x00563dc8
int g_triangleCount;

// GLOBAL: SPEL 0x00563dcc
int g_indexCount;

// GLOBAL: SPEL 0x0058af28
Mesh* g_meshes = 0;

// One for each mesh, 0 when it cannot be damaged. This is the first member of the array that the
// messages of the program call g_damages.
// GLOBAL: SPEL 0x005697c0
Damage** g_damages = 0;

// The original forgets the file and the line that the message asks for.
inline int ObjectType::GetMesh()
{
    switch (m_kind)
    {
    case 1:
        return m_mesh;
    case 2:
        return g_meshItems[g_meshLists[m_list].m_items[m_index]].m_mesh;
    }
    FatalError("(%s):%d Invalid object type.");
    return 0;
}

// The same without the check.
inline int ObjectType::FindMesh()
{
    int mesh;
    switch (m_kind)
    {
    case 1:
        mesh = m_mesh;
        break;
    case 2:
        mesh = g_meshItems[g_meshLists[m_list].m_items[m_index]].m_mesh;
        break;
    }
    return mesh;
}

// FUNCTION: SPEL 0x00472c60
void AlphaObjects::Add(int type)
{
    m_types[m_count] = type;
    m_count++;
    if (m_count >= ALPHA_OBJECT_COUNT)
    {
        Log("%s;(%d) num alphaobjects > max = %d", SOURCE, 79, ALPHA_OBJECT_COUNT);
        m_count = ALPHA_OBJECT_COUNT - 1;
    }
}

// FUNCTION: SPEL 0x00472cb0
void AlphaObjects::Draw()
{
    HRESULT error;
    for (int i = 0; i < m_count; i++)
    {
        if (g_objectTypes[m_types[i]].m_shadeMode != 3)
        {
            error = g_device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
            if (error != 0)
                FatalError(" %s(%d) : *ZBUFFER* error setting render state <%s>\n", SOURCE, 93, GetDirect3DError(error));
        }
        else
        {
            error = g_device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
            if (error != 0)
                FatalError("%s(%d) : *ZBUFFER* error setting render state <%s>\n", SOURCE, 97, GetDirect3DError(error));
        }
        g_device->SetRenderState(D3DRENDERSTATE_SRCBLEND, g_blends[g_objectTypes[m_types[i]].m_shadeMode].m_source);
        g_device->SetRenderState(D3DRENDERSTATE_DESTBLEND, g_blends[g_objectTypes[m_types[i]].m_shadeMode].m_destination);
        ObjectType* type = &g_objectTypes[m_types[i]];
        if (type->m_isVisible)
            type->Draw();
    }
    error = g_device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    if (error != 0)
        FatalError("%s(%d) : *ZBUFFER* error setting render state <%s>\n", SOURCE, 110, GetDirect3DError(error));
    m_count = 0;
}

// FUNCTION: SPEL 0x00472fe0
int GetTriangleCount()
{
    return g_triangleCount;
}

// FUNCTION: SPEL 0x00472ff0
int GetIndexCount()
{
    return g_indexCount;
}

// FUNCTION: SPEL 0x00473000
void CountTriangles(int index)
{
    ObjectType* type = &g_objectTypes[index];
    int mesh = type->m_mesh;
    if (mesh == -1)
        mesh = g_meshItems[g_meshLists[type->m_list].m_items[type->m_index]].m_mesh;
    g_triangleCount += g_meshes[mesh].m_indexCount / 3;
    g_indexCount += g_meshes[mesh].m_indexCount;
}

// FUNCTION: SPEL 0x00473090
void AllocateObjects(int count)
{
    g_objectArray.Allocate(count);
}

// FUNCTION: SPEL 0x00473120
int CreateObjectFromList(Vector3 position, Vector3 angle, int list, int item, int (*unk0x68)(int), void (*unk0x70)(),
                         int state, int sample)
{
    int index = g_objectArray.New();
    g_objects[index].CreateFromList(index, position, angle, list, item, unk0x68, unk0x70, state, sample);
    return index;
}

// FUNCTION: SPEL 0x00473240
int CreateObject(Vector3 position, Vector3 angle, int mesh, int texture, int (*unk0x68)(int), void (*unk0x70)(),
                 int state, int sample)
{
    int index = g_objectArray.New();
    Log("Adding main object (%d)\n", index);
    Log("\tmesh %d texture %d\n", mesh, texture);
    g_objects[index].Create(index, position, angle, mesh, texture, unk0x68, unk0x70, state, sample);
    return index;
}

// An object that is too light does not move. The inertia is that of a flat box.
// FUNCTION: SPEL 0x00473370
void SetObjectBody(int index, Vector3 velocity, float turnSpeed, float mass, float restitution, float width,
                   float length)
{
    Log("Init physics for main-object (%d)\n", index);
    Object* object = &g_objects[index];
    object->m_hasBody = 1;
    if (mass < 0.1f)
    {
        object->m_inverseMass = 0.0f;
        object->m_inverseInertia = 0.0f;
    }
    else
    {
        object->m_inverseMass = 1.0f / mass;
        object->m_inverseInertia = 1.0f / ((width * width + length * length) * (mass * (1.0f / 12.0f)));
    }
    if (restitution < 0.0f || restitution > 1.0f)
        FatalError("%s[%d] : Invalid coef. of restitution [%f]\n", SOURCE, 929, restitution);
    object->m_restitution = restitution;
    object->GetVelocity() = velocity;
    object->m_turnSpeed = turnSpeed;
}

// FUNCTION: SPEL 0x00473470
void DeleteObject(int index)
{
    int type = g_objects[index].m_type;
    g_objectArray.Free(index);
    g_objectTypes[type].m_isVisible = 0;
    DeleteObjectType(type);
}

// FUNCTION: SPEL 0x004734b0
// Object::Object

// SYNTHETIC: SPEL 0x004735e0
// Object::~Object

// FUNCTION: SPEL 0x00473760
void Object::Create(int index, Vector3 position, Vector3 angle, int mesh, int texture, int (*unk0x68)(int),
                    void (*unk0x70)(), int state, int sample)
{
    m_state = state;
    m_sample = sample;
    m_unk0x68 = unk0x68;
    m_unk0x70 = unk0x70;
    m_unk0x18 = 0;
    m_type = CreateMeshType(position, angle, mesh, texture, DoNothing);
    g_objectTypes[m_type].m_object = index;
    g_objectTypes[m_type].m_unk0xa1 = 2;
    g_objectTypes[m_type].m_isVisible = 1;
    g_objectTypes[m_type].UpdateMatrix();
    int number = g_objectTypes[m_type].FindMesh();
    if (g_damages[number])
    {
        m_unk0xdc = number;
        m_unk0xe0 = CopyMesh(number);
    }
}

// FUNCTION: SPEL 0x004738d0
void Object::CreateFromList(int index, Vector3 position, Vector3 angle, int list, int item, int (*unk0x68)(int),
                            void (*unk0x70)(), int state, int sample)
{
    m_state = state;
    m_sample = sample;
    m_unk0x68 = unk0x68;
    m_unk0x70 = unk0x70;
    m_unk0x18 = 0;
    m_type = CreateObjectType(position, angle, list, item, DoNothing);
    g_objectTypes[m_type].m_object = index;
    g_objectTypes[m_type].m_unk0xa1 = 2;
    g_objectTypes[m_type].m_isVisible = 1;
    g_objectTypes[m_type].UpdateMatrix();
    int number = g_objectTypes[m_type].FindMesh();
    if (g_damages[number])
    {
        m_unk0xdc = number;
        m_unk0xe0 = CopyMesh(number);
    }
}

// FUNCTION: SPEL 0x00473a40
void Object::SetColor(unsigned int color)
{
    int mesh = g_objectTypes[m_type].GetMesh();
    for (int i = 0; i < g_meshes[mesh].m_vertexCount; i++)
        g_meshes[mesh].m_vertices[i].color = color;
}

// FUNCTION: SPEL 0x00473af0
void Object::SetVertexColor(unsigned int color)
{
    m_color = color;
}

// FUNCTION: SPEL 0x00473b00
unsigned int Object::GetVertexColor()
{
    return m_color;
}

// FUNCTION: SPEL 0x00473b10
void Object::SetSubObjectColor(unsigned int color)
{
    for (int i = 0; i < m_subObjectCount; i++)
    {
        ObjectType* type = &g_objectTypes[m_subObjects[i]];
        int blend = type->m_shadeMode;
        if (blend != 2)
        {
            int mesh = type->FindMesh();
            if (blend != 1)
            {
                for (int j = 0; j < g_meshes[mesh].m_vertexCount; j++)
                    g_meshes[mesh].m_vertices[j].color = color;
            }
        }
    }
}

// FUNCTION: SPEL 0x00473ef0
int Object::GetSubObject(int index)
{
    if (index >= m_subObjectCount)
        FatalError("%s[%d] : Sub-object not yet initialized (%d)\n", SOURCE, 624, index);
    return m_subObjects[index];
}

// FUNCTION: SPEL 0x00473f30
int Object::GetDamageLevelCount()
{
    return g_damages[m_unk0xdc]->m_levelCount;
}

// FUNCTION: SPEL 0x00474520
int Object::GetMesh()
{
    return g_objectTypes[m_type].GetMesh();
}

// Adds a force on the object at a point of it. The height of the point does not matter.
// FUNCTION: SPEL 0x00474cf0
void Object::AddForce(Vector3 force, Vector3 at)
{
    at.z = -at.z;
    m_forceX += force.x;
    m_forceY += force.y;
    m_forceZ += force.z;
    m_torque += at.x * force.z + force.x * at.z;
}

// TEMPLATE: SPEL 0x00476820
// T_ARRAY<Object>::Allocate
