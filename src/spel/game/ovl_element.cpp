// The base class of the parts of the race overlay. The file has no known name: it lies between
// Ovl_Dashboard.cpp and Ovl_Portraits.cpp, so this one is a guess. The names are ours.
#include "ovl_element.h"

// FUNCTION: SPEL 0x0046c570
COverlayElement::COverlayElement(CHudManager* manager, const std::string& name) : m_manager(manager), m_name(name)
{
}

// FUNCTION: SPEL 0x0046c6c0
COverlayElement::~COverlayElement()
{
}

// SYNTHETIC: SPEL 0x0046c710
// $CRT_CPP_Initializer
