// What a device can do. Original file: C:\libraries\dx3d\D3devdsc.cpp. The functions before 0x0048ffd0 lie
// between Txformat.cpp and it, and Print lies between it and D3dinfo.cpp; that they belong here is a guess.
// The names are ours.
//
// A question that the driver did not answer gives -1, which counts as a yes where the answer is yes or no.
#include "d3dev.h"

// The original has one function for all empty destructors, 0x004b80b0, and that one has another name here.
DeviceDescription::~DeviceDescription()
{
}
