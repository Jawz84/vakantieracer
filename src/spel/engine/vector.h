// The vectors of the game are Microsoft's, with the operators that d3dtypes.h has for C++.
#ifndef VECTOR_H
#define VECTOR_H

#include <windows.h>
#include <math.h>

// The operators call each other. Not all of them were copied into the caller: these three are
// functions of their own in the program.
// TEMPLATE: SPEL 0x00409eb0
// ??0_D3DVECTOR@@QAE@MMM@Z

// TEMPLATE: SPEL 0x00409ed0
// ?SquareMagnitude@@YAMABU_D3DVECTOR@@@Z

// TEMPLATE: SPEL 0x0044f100
// ??K@YA?AU_D3DVECTOR@@ABU0@M@Z

// The constructor of a corner is a function of its own when a global array has corners. It does
// nothing.
// TEMPLATE: SPEL 0x0047cf20
// ??0_D3DLVERTEX@@QAE@XZ

// The code of 0x004284d0 needs the limit on the depth. How the original got it is not known.
#pragma inline_depth(2)
#define D3D_OVERLOADS
#include <d3dtypes.h>
#pragma inline_depth()

typedef D3DVECTOR Vector3;

#endif
