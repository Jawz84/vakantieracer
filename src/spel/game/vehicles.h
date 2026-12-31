// The cars that can take part in a race. Defined in car_data.cpp; the names are ours.
#ifndef VEHICLES_H
#define VEHICLES_H

#include <string>
#include <vector>

// A line of the file with the cars.
struct Vehicle
{
    const std::string& GetDriver()
    {
        return m_driver;
    }

    int GetMass()
    {
        return m_mass;
    }
    int GetType()
    {
        return m_type;
    }

    std::string m_name;
    std::string m_model;
    std::string m_driver;
    std::string m_sound;
    int m_mass;
    int m_type;
    int m_price;
};

// VTABLE: SPEL 0x004e040c
class Vehicles
{
public:
    // FUNCTION: SPEL 0x00415a10
    Vehicles()
    {
        m_items = new std::vector<Vehicle>;
    }

    // 0x00415940. The compiler copies it into its caller here, unlike in the original.
    ~Vehicles()
    {
        delete m_items;
        m_items = 0;
    }

    // FUNCTION: SPEL 0x00415bc0
    virtual int GetCount()
    {
        return m_items->size();
    }

    // FUNCTION: SPEL 0x00415c10
    virtual void Clear()
    {
        m_items->clear();
    }

    // FUNCTION: SPEL 0x00415bf0
    virtual Vehicle& GetLast()
    {
        return (*m_items)[GetCount() - 1];
    }

    void Print();
    void Read(const std::string& file, const std::string& section);
    void ReadLeague(const std::string& file, int league);
    int Find(const std::string& name);
    Vehicle& Get(const std::string& name);

    std::vector<Vehicle>* m_items;
};

extern Vehicles g_vehicles; // 0x00516e00

#endif
