// Objects that are made by the name of their class. Original file: DaviSupportLib\include\
// FactoryManager.hpp. The class CFacManException has its real name, the other names are ours.
//
// The messages have the path and the line of the original source, so they are written out here.
#ifndef FACTORYMANAGER_H
#define FACTORYMANAGER_H

#include <exception>
#include <string.h>
#include <string>

#include "container.h"
#include "format.h"

// VTABLE: SPEL 0x004e1460
class CFacManException : public std::exception
{
public:
    // FUNCTION: SPEL 0x004b27f0
    CFacManException(const std::string& message) { m_message = message; }

    const std::string& GetText() const { return m_message; }
    std::string m_message;
};

// What throw needs to know about the class.
// GLOBAL: SPEL 0x004ebbf8
// _TI2?AVCFacManException@@

#define THROW_FACMAN(source, line, message)                                                        \
    throw CFacManException(FormatString("FacMan exception in: %s (%d)\n", source, line) + message)

#define FACTORY_SOURCE "..\\Libs\\DaviSupportLib\\include\\FactoryManager.hpp"

template <class T>
class Creator
{
public:
    Creator();
    ~Creator() {}

    virtual T* Create() = 0;

    std::string m_name;
};

template <class T>
class FactoryManager
{
public:
    ~FactoryManager();
    void CreateObject(const std::string& name);
    void RemoveObject(int index);

    int Count() { return m_objects.Count(); }
    T* Get(int index) { return m_objects[index]; }

    int FindCreator(const std::string& name);
    void AddCreator(Creator<T>* creator);

    Container<T*> m_objects;
    Container<Creator<T>*> m_creators;
};

template <class T>
Creator<T>::Creator() : m_name("CBase")
{
}

template <class T>
FactoryManager<T>::~FactoryManager()
{
    int count = m_objects.Count();
    for (int i = 0; i < count; i++)
        RemoveObject(0);
}

template <class T>
void FactoryManager<T>::CreateObject(const std::string& name)
{
    int index = FindCreator(name);
    if (index == -1)
        THROW_FACMAN(FACTORY_SOURCE, 71, std::string("Unable to find typecreator :") + name);
    m_objects.Add(m_creators[index]->Create());
}

template <class T>
void FactoryManager<T>::RemoveObject(int index)
{
    if (index < 0 || index >= m_objects.Count())
        THROW_FACMAN(FACTORY_SOURCE, 84,
                     FormatString("Illegal object-index to remove : %d", index));
    delete m_objects[index];
    m_objects.Remove(index, REMOVE_KEEP_ORDER);
}

template <class T>
int FactoryManager<T>::FindCreator(const std::string& name)
{
    int count = m_creators.Count();
    for (int i = 0; i < count; i++)
    {
        if (!strcmpi(m_creators[i]->m_name.c_str(), name.c_str()))
            return i;
    }
    return -1;
}

template <class T>
void FactoryManager<T>::AddCreator(Creator<T>* creator)
{
    if (!creator)
        THROW_FACMAN(FACTORY_SOURCE, 99, std::string("NULL-pointer passed as a creator"));
    if (FindCreator(creator->m_name) != -1)
        THROW_FACMAN(FACTORY_SOURCE, 104,
                     std::string("Trying to add creator that already exists!"));
    m_creators.Add(creator);
}

#endif
