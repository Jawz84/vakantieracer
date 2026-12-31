// The police radio. The names are ours; docs/reference/cops.md describes the messages.
#ifndef AI_RADIO_H
#define AI_RADIO_H

struct Vehicle;

const int RACER_COUNT = 7;

// The numbers of sounds that are played one after the other.
class SampleList
{
public:
    SampleList();
    ~SampleList();
    bool Add(int sample);
    bool Set(int index, int sample);
    bool IsLoaded(int index);
    bool Next(int* sample);
    bool Create(int size);
    bool PlayNext(int* sample);
    bool Play(int index, int* sample);
    bool IsPlaying();

private:
    int m_size;
    int m_count;
    int m_current;
    int* m_samples; // -1 for none
};

class CopRadio
{
public:
    CopRadio();
    ~CopRadio();
    int GetPlace();
    void SetPlace(int trigger);
    void LoadCar(const Vehicle& vehicle);
    int FindPlace(int trigger);
    void LoadPlace(int place);
    void Load();
    int LoadHorn(int racer);
    int LoadCollision(int racer, int index);
    int LoadPassing(int racer, int index);
    void LoadRacers();
    void Say(int message, int object);
    void Reset();
    void SetVolumes();
    void Update();

private:
    SampleList m_cars;
    SampleList m_starts;
    SampleList m_stays;
    SampleList m_places;
    SampleList m_blocks;
    SampleList m_blockAnswers;
    SampleList m_megaphone;
    SampleList* m_collision;
    SampleList* m_passing;
    SampleList* m_horn;
    SampleList m_collisions[RACER_COUNT];
    SampleList m_passings[RACER_COUNT];
    SampleList m_horns[RACER_COUNT];
    int m_sample; // that is played now
    int m_place;
    int m_object;
    int m_state;
    int m_message;
};

extern CopRadio g_copRadio; // 0x00516ae0

#endif
