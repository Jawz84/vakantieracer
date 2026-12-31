// Makes objects of one class. Original file: DaviSupportLib\include\CommonCreator.hpp. The names
// are ours.
#ifndef COMMONCREATOR_H
#define COMMONCREATOR_H

#include "factorymanager.h"

template <class T, class Base>
class CommonCreator : public Creator<Base>
{
public:
    ~CommonCreator() {}
    virtual Base* Create();
};

template <class T, class Base>
Base* CommonCreator<T, Base>::Create()
{
    T* object = new T;
    if (!object)
        THROW_FACMAN("..\\Libs\\DaviSupportLib\\include\\CommonCreator.hpp", 46,
                     std::string("Unable to create object of type:") + m_name);
    return object;
}

#endif
