# Worked example: one function from start to match

This follows `ChunkDistance` in `spel.dat`, a function of 45 bytes at `0x4773c0`, through three attempts: 38%, 95% and a match. The output below is what the tools printed. The function is already done, so you can try it yourself: empty its body in `src/spel/engine/ifc_main.cpp` and follow along.

You need the setup from the [README](../README.md#setup). [How matching works](https://github.com/NL-Retro-Decomps/.github/blob/main/docs/HOW-MATCHING-WORKS.md) explains the idea behind it.

## 1. What do we know already?

`data/spel.csv` has a line for every function:

```
004773c0|45|game||||Ifc_main.cpp-tmg_main.cpp|0||chunk_distance|the distance between two chunks, by the shorter way round
```

- The size is 45 bytes.
- It lies between code from `Ifc_main.cpp` and code from `tmg_main.cpp`. The linker keeps the functions of one source file together, so it is from one of those two, or from a file between them.
- It calls no other function of the game (the `0`).
- The name and the purpose are ours. They come from reading the functions that use it.

A track is cut into numbered pieces, which the game calls chunks.

## 2. Read the disassembly

```sh
.venv/bin/python -I tools/analysis/disasm.py orig/spel.dat 0x4773c0
```

The tool also prints the bytes; the comments here are added:

```
004773c0  mov eax, dword ptr [esp + 4]     ; the first argument, a
004773c4  mov ecx, dword ptr [esp + 8]     ; the second argument, b
004773c8  sub eax, ecx                     ; a - b
004773ca  push esi
004773cb  mov esi, dword ptr [0x565aec]    ; a global variable
004773d1  cdq                              ; edx = 0, or -1 when eax is negative
004773d2  mov ecx, eax
004773d4  mov eax, esi
004773d6  xor ecx, edx
004773d8  sub ecx, edx                     ; ecx = a - b without its minus sign
004773da  cdq
004773db  sub eax, edx
004773dd  sar eax, 1                       ; eax = the global / 2
004773df  cmp ecx, eax
004773e1  jle 0x4773e9                     ; not more than half? go to the end
004773e3  mov eax, esi
004773e5  pop esi
004773e6  sub eax, ecx                     ; return the global - ecx
004773e8  ret
004773e9  mov eax, ecx                     ; return ecx
004773eb  pop esi
004773ec  ret
```

What to know when you read this:

- **Arguments** are on the stack: `[esp + 4]` is the first, `[esp + 8]` the second. The result of a function goes in `eax`.
- **`cdq`, `xor`, `sub`** together take the minus sign away. `cdq` fills `edx` with the sign of `eax`: 0 or -1. With 0 nothing changes. With -1, `xor` turns all bits around and `sub` adds one, which is how a computer negates a number.
- **`cdq`, `sub`, `sar 1`** together are `/ 2` for a number that can be negative. Shifting alone would round -3 / 2 to -2, while C++ wants -1; the first two instructions repair that.

You will meet both groups all over the game.

So the function takes the difference between two chunk numbers. When that is more than half of the global variable, it returns the variable minus the difference. That fits a circuit: with 100 chunks, chunk 95 and chunk 5 are 10 apart, not 90. So the variable is the number of chunks. That is a conclusion from how it is used, and the comment in the source says so.

## 3. First attempt: 38%

```cpp
// GLOBAL: SPEL 0x00565aec
int g_chunkCount;

// FUNCTION: SPEL 0x004773c0
int ChunkDistance(int a, int b)
{
    int distance = a - b;
    if (distance < 0)
        distance = -distance;
    if (distance > g_chunkCount / 2)
        distance = g_chunkCount - distance;
    return distance;
}
```

The lines that start with `//` tell the comparison which address belongs to what. Build and compare:

```sh
.venv/bin/python -I tools/build/build.py spel
tools/reccmp.sh spel --verbose 0x4773c0
```

A line with `-` is only in the original, a line with `+` only in ours. A part of the output:

```
0x4773d1 : -cdq
0x4773d2 : -mov ecx, eax
0x4773d4 : -mov eax, esi
0x4773d6 : -xor ecx, edx
0x4773d8 : -sub ecx, edx
         : +mov esi, dword ptr [esp + 8]
         : +sub esi, eax
         : +jns 0x2     (ifc_main.cpp:26)
         : +neg esi     (ifc_main.cpp:27)

ChunkDistance is only 38.10% similar to the original, diff above
```

The code does the right thing, but we ask for exactly the same instructions. For our `if`, the compiler made a jump (`jns`) and a `neg`. The original has no jump there.

## 4. Second attempt: 95%

The group without a jump is what this compiler makes of `abs`, from `stdlib.h`:

```cpp
#include <stdlib.h>

int ChunkDistance(int a, int b)
{
    int distance = abs(a - b);
    if (distance > g_chunkCount / 2)
        distance = g_chunkCount - distance;
    return distance;
}
```

```
0x4773e1 : jle 0x6
         : +sub esi, ecx        (ifc_main.cpp:27)
0x4773e3 : mov eax, esi
0x4773e5 : pop esi
0x4773e6 : -sub eax, ecx
0x4773e8 : ret                  (ifc_main.cpp:29)

ChunkDistance is only 95.45% similar to the original, diff above
```

One instruction is left. Ours subtracts in `esi` and then copies the result to `eax`. The original copies first and subtracts in `eax`, the register for the result.

## 5. Third attempt: a match

In our source the subtraction changes a variable, which is returned later. The original works in the result register straight away. So try to return the subtraction itself:

```cpp
int ChunkDistance(int a, int b)
{
    int distance = abs(a - b);
    if (distance > g_chunkCount / 2)
        return g_chunkCount - distance;
    return distance;
}
```

```
0x4773c0: ChunkDistance 100% match.

✨ OK! ✨
```

All three versions give the same answers. Only the last one gives the same machine code, so it is the closest we can get to what the programmers wrote. Their names and comments are gone for good.

## 6. Finish

Run `tools/check.sh`. It builds everything, prints `NEW` for your function and fails when another function no longer matches. Then open a pull request, as [CONTRIBUTING.md](../CONTRIBUTING.md#pull-requests) describes.

## Your own function

- `python3 -I tools/starters.py` lists small functions whose purpose or file is known.
- Get the behaviour right first. Then change the shape: `if` with `else` or an early `return`, a variable more or less, a library function in place of your own code.
- Most functions take more than three attempts. [MATCHING.md](MATCHING.md) has more to try, and [COMPILER.md](COMPILER.md) what we know about the compilers. Add what you find.
- For `Menu.exe` the steps are the same, in Delphi and with other tools: see [MATCHING.md](MATCHING.md#menuexe).
