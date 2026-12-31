// A list with virtual functions, which the configuration files and the console use. The names are
// ours.
#ifndef GAME_LIST_H
#define GAME_LIST_H

#include <list>

template <class T> class IList
{
public:
    virtual int GetCount() = 0;
    virtual void Clear() = 0;
    virtual T& GetLast() = 0;
    virtual T& GetFirst() = 0;
};

template <class T> class List : public IList<T>
{
public:
    virtual int GetCount()
    {
        return m_items.size();
    }

    virtual void Clear()
    {
        m_items.clear();
    }

    virtual T& GetLast()
    {
        return m_items.back();
    }

    virtual T& GetFirst()
    {
        return m_items.front();
    }

    void Add(const T& item)
    {
        m_items.push_back(item);
    }

    void Remove(int index)
    {
        m_items.erase(GetPosition(index));
    }

    T& operator[](int index)
    {
        return *GetPosition(index);
    }

private:
    std::list<T>::iterator GetPosition(int index)
    {
        std::list<T>::iterator position = m_items.begin();
        for (int i = 0; i < index; i++)
            position++;
        return position;
    }

    std::list<T> m_items;
};

#endif
