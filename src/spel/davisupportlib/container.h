// A list that the HUD and the input library both use. That it comes from Davilex's DaviSupportLib is a
// guess; the names are ours. CHudList (hud_object.h) is the same but for Add: with the Add below
// CHudComposite::Add does not match.
#ifndef CONTAINER_H
#define CONTAINER_H

#include <vector>

template <class T>
class Container
{
public:
    Container()
    {
        std::vector<T>* items = new std::vector<T>;
        m_items = items;
    }

    Container(const Container& other)
    {
        m_items = new std::vector<T>;
        *m_items = *other.m_items;
    }

    ~Container()
    {
        if (m_items)
            delete m_items;
        m_items = 0;
    }

    virtual int Count() { return m_items->size(); }
    virtual void Clear() { m_items->clear(); }
    virtual T& Last() { return (*m_items)[Count() - 1]; }
    virtual T* First() { return m_items->begin(); }

    T& operator[](int index) { return (*m_items)[index]; }

    T& Add(const T& item)
    {
        m_items->push_back(item);
        return m_items->back();
    }

private:
    std::vector<T>* m_items;
};

#endif
