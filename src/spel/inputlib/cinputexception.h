// What the input library throws. The class name is original (its run-time type information is in
// the program); the other names are ours.
#ifndef CINPUTEXCEPTION_H
#define CINPUTEXCEPTION_H

#include <exception>
#include <string>

class CInputException : public std::exception
{
public:
    CInputException(const std::string& message); // 0x004b4980

private:
    std::string m_message; // 0x0c
};

// What the compiler writes for a throw of CInputException.
// GLOBAL: SPEL 0x004ebb80
// _TI2?AVCInputException@@

// Formats into a buffer of 1024 characters.
std::string FormatString(const char* format, ...); // 0x004709e0

#endif
