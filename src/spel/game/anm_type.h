// The objects whose mesh changes all the time, and the frames that they show. Defined in
// anm_type.cpp; the names are ours.
#ifndef ANM_TYPE_H
#define ANM_TYPE_H

struct AnimFrame
{
    int m_mesh;     // the index in the list of meshes of the object
    int m_duration; // in milliseconds
};

// An animation, for all objects with one of these lists of meshes.
class AnimType
{
public:
    AnimType();
    ~AnimType();

    void ReadNames(const char* line);
    bool IsTypeOf(int object);
    void SetFrame(int index, int mesh, int duration);
    AnimFrame GetFrame(int index);
    void AllocateFrames(int count);
    int GetFrameCount() { return m_frameCount; }

private:
    void DeleteNames();
    void DeleteFrames();

    char** m_names; // of the lists
    int m_nameCount;
    AnimFrame* m_frames;
    int m_frameCount;
};

// An object with an animation.
struct AnimObject
{
    AnimObject();
    ~AnimObject();

    int m_object;
    int m_time; // that the frame is shown, in milliseconds
    int m_type;
    int m_frame;
};

const int ANIM_OBJECT_COUNT = 64;

class AnimTypes
{
public:
    AnimTypes();
    ~AnimTypes();

    void Load(const char* config);
    bool Update(int object);
    void AddObject(int object);

private:
    void AllocateTypes(int count);
    void DeleteTypes();
    int FindObject(int object);
    int FindType(int object);

    AnimType* m_types;
    int m_typeCount;
    AnimObject m_objects[ANIM_OBJECT_COUNT];
    int m_objectCount;
};

extern AnimTypes g_animTypes; // 0x00563538

#endif
