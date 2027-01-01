// A sound that can be played at a place in the world. Original file:
// C:\work\sound_lib\csndsrc.cpp. The functions before 0x00470cb0 lie between Ovl_WaitScreen.cpp and
// it, and those after 0x00471140 between it and csslist.cpp, so for these the file is a guess. The
// names of the functions are ours.
//
// The messages have the path and the line of the original source, so they are written out here.
#include "csndsrc.h"

#include "../dxdraw/initlib.h"
#include "../dxdraw/sound.h"
#include "csndeng.h"

#define SOURCE "C:\\work\\sound_lib\\csndsrc.cpp"

// FUNCTION: SPEL 0x00470b10
void CSndSource::Dump()
{
    Log("=== Dump of object CSndSource ===\n");
    m_type.Dump();
    Log("m_SndBuffer: %d\n", m_sndBuffer);
    Log("Original frequency: %d\n", m_originalFrequency);
    Log("ID: %d\n", m_id);
    Log("Created: %d\n", m_created);
    Log("Current pitch: %d\n", m_pitch);
    Log("Current volume %d\n", m_volume);
    Log("PreMaster volume %d\n", m_preMasterVolume);
    Log("Current panning %d\n", m_panning);
}

// FUNCTION: SPEL 0x00470ba0
void CSndSource::Clear()
{
    m_sndBuffer = -1;
    m_originalFrequency = -1;
    m_id = -1;
    m_pitch = 0;
    m_volume = 100;
    m_preMasterVolume = 100;
    m_panning = 0;
    m_engine = 0;
    m_created = 0;
}

// FUNCTION: SPEL 0x00470bd0
CSndSource::CSndSource()
{
    Clear();
}

// FUNCTION: SPEL 0x00470bf0
CSndSource::CSndSource(CSndEngine* engine, const CSndType& type, int id)
{
    Clear();
    Create(engine, type, id);
}

// FUNCTION: SPEL 0x00470c50
CSndSource::~CSndSource()
{
    if (IsPlaying())
        UnloadSound(m_sndBuffer);
}

// FUNCTION: SPEL 0x00470cb0
void CSndSource::Create(CSndEngine* engine, const CSndType& type, int id)
{
    Check(!m_created, "%s (%d) Sound source already created!\nFilename:%s", SOURCE, 176, type.m_filename.c_str());
    m_type = type;
    SetId(id);
    m_engine = engine;
    if (m_type.m_preload)
        m_sndBuffer = LoadSoundFile(m_type.m_filename.c_str(), 0);
    m_created = 1;
}

// FUNCTION: SPEL 0x00470d90
void CSndSource::SetVolume(int volume)
{
    CheckRange(volume, 0, 100, SOURCE, 211);
    m_volume = volume;
    UpdateVolume();
}

// The volume in percent as hundredths of a decibel. 100 gives -100, for which there is no reason
// that we know.
// FUNCTION: SPEL 0x00470dc0
int CSndSource::ToDecibels(int volume)
{
    int decibels = (volume - 100) * 3900 / 100 - 100;
    CheckRange(decibels, -4000, -100, SOURCE, 245);
    return decibels;
}

// FUNCTION: SPEL 0x00470e10
void CSndSource::UpdateVolume()
{
    if (IsPlaying())
        SetSoundVolume(m_sndBuffer, ToDecibels(GetTotalVolume()));
}

// FUNCTION: SPEL 0x00470e40
void CSndSource::SetPitch(int pitch)
{
    int frequency;
    if (IsPlaying())
    {
        frequency = m_originalFrequency + m_originalFrequency * pitch / 100;
        ClipValue(&frequency, 100, 100000);
        SetSoundFrequency(m_sndBuffer, frequency);
    }
    m_pitch = pitch;
}

// FUNCTION: SPEL 0x00470eb0
void CSndSource::SetPanning(int panning)
{
    if (IsPlaying())
    {
        CheckRange(panning, -10000, 10000, SOURCE, 360);
        SetSoundPanning(m_sndBuffer, panning);
    }
    m_panning = panning;
}

// FUNCTION: SPEL 0x00470f00
void CSndSource::Start(int loop)
{
    int flags = 0;
    if (loop)
        flags = 1;
    int volume = ToDecibels(GetTotalVolume());
    m_sndBuffer = PlaySoundFile(m_type.m_filename.c_str(), volume, flags);
    Check(m_id != -1, "%s (%d) ID not set for this sound source!", SOURCE, 403);
    SetSoundOwner(m_sndBuffer, m_id);
    SetSoundFrequency(m_sndBuffer, 0);
    m_originalFrequency = GetSoundFrequency(m_sndBuffer);
    SetPanning(m_panning);
    SetPitch(m_pitch);
}

// FUNCTION: SPEL 0x00470fa0
void CSndSource::Play(int loop)
{
    if (!IsPlaying())
        Start(loop);
}

// FUNCTION: SPEL 0x00470fc0
void CSndSource::Stop()
{
    if (IsPlaying())
    {
        StopSound(m_sndBuffer);
        m_sndBuffer = -1;
    }
}

// The status of the DirectSound buffer.
// FUNCTION: SPEL 0x00470ff0
int CSndSource::GetStatus()
{
    if (!g_soundEnabled)
        return 0;
    CheckRange(m_sndBuffer, 0, g_soundBufferCount - 1, SOURCE, 554);
    if (!g_soundBuffers[m_sndBuffer].m_isUsed)
        return 0;
    DWORD status;
    HRESULT result = g_soundBuffers[m_sndBuffer].m_buffer->GetStatus(&status);
    Check(result == DS_OK, "%s (%d) Getting sound status failed %d\n",
          SOURCE, 564, m_sndBuffer);
    return status;
}

// FUNCTION: SPEL 0x00471080
int CSndSource::IsPlaying()
{
    if (m_sndBuffer != -1 && GetSoundOwner(m_sndBuffer) == m_id)
        return GetStatus() & DSBSTATUS_PLAYING;
    return 0;
}

// FUNCTION: SPEL 0x004710b0
int CSndSource::GetTotalVolume()
{
    CSndEngine* engine = GetEngine();
    int volume = m_volume * m_type.m_localVolume / 100 * m_preMasterVolume / 100 * engine->m_masterVolume / 100;
    CheckRange(volume, 0, 100, SOURCE, 633);
    return volume;
}

// The divisor is the speed of sound, so the speeds are probably in metres per second.
// FUNCTION: SPEL 0x00471140
int CSndSource::GetDopplerPitch(D3DVECTOR listenerVelocity, D3DVECTOR velocity, D3DVECTOR direction)
{
    int doppler = m_type.m_doppler;
    if (!doppler)
        return 0;
    float speed = DotProduct(velocity - listenerVelocity, direction);
    float pitch = -(speed / CSndEngine::s_speedOfSound);
    return doppler * pitch;
}

// Written as side * 2.0f + 2.0f, the compiler adds first: (side + 1.0f) * 2.0f. The original
// multiplies first.
// FUNCTION: SPEL 0x004711a0
int CSndSource::GetPanning(const D3DVECTOR& direction, const D3DVECTOR& front)
{
    float side = direction.z * front.x - front.z * direction.x;
    float power;
    int panning;
    if (side < 0.0f)
    {
        power = -side;
        power *= 2.0f;
        power += 2.0f;
        panning = -pow(10.0, power);
    }
    else
    {
        power = side;
        power *= 2.0f;
        power += 2.0f;
        panning = pow(10.0, power);
    }
    ClipValue(&panning, -10000, 10000);
    return panning;
}

// FUNCTION: SPEL 0x00471220
int CSndSource::GetDistanceVolume(float distance)
{
    int volume = 100 - (int)distance * 100 / m_type.m_range;
    ClipValue(&volume, 0, 100);
    return volume;
}

// FUNCTION: SPEL 0x00471260
void CSndSource::GetListener(D3DVECTOR* position, D3DVECTOR* front, D3DVECTOR* velocity)
{
    D3DMATRIX matrix;
    GetEngine()->GetListener(&matrix, velocity);
    position->x = matrix._41;
    position->y = matrix._42;
    position->z = matrix._43;
    front->x = matrix._31;
    front->y = matrix._32;
    front->z = matrix._33;
}

// Starts, changes or stops the sound for its distance to the listener.
// FUNCTION: SPEL 0x004712e0
void CSndSource::Update(D3DVECTOR position, D3DVECTOR velocity, int loop)
{
    D3DVECTOR listener, front, listenerVelocity;
    GetListener(&listener, &front, &listenerVelocity);
    D3DVECTOR relative = position - listener;
    float distance = Magnitude(relative);
    if (distance >= m_type.m_range)
    {
        if (IsPlaying())
            Stop();
        return;
    }

    D3DVECTOR direction;
    if (distance == 0.0f)
        direction = D3DVECTOR(0.0f, 1.0f, 0.0f);
    else
    {
        direction.x = relative.x / distance;
        direction.y = relative.y / distance;
        direction.z = relative.z / distance;
    }

    if (!IsPlaying())
        Play(loop);
    m_volume = GetDistanceVolume(distance);
    UpdateVolume();
    SetPanning(GetPanning(direction, front));
    SetPitch(GetDopplerPitch(listenerVelocity, velocity, direction));
}

// SYNTHETIC: SPEL 0x00471480
// $CRT_CPP_Initializer
