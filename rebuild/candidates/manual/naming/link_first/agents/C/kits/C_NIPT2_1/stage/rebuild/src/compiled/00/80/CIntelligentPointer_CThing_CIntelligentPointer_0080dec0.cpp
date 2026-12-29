// `anonymous namespace'::CIsFirstElementEqualTo::CIsFirstElementEqualTo(const CIsFirstElementEqualTo&) -- the copy constructor that the compiler writes: the held CIntelligentPointer<CThing> is copied (base constructor, table 0x01238C6C, SetPItem of the other's item)
// Leaf: ??0CIsFirstElementEqualTo@?A0x41ace303@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080DEC0, 37 bytes. No direct caller: the by-value copies in find_if 0x0080E2A0 and remove_if 0x0080E2F0 are expanded.
// Name: FableWin.pdb and Ego_d.pdb, only in tcd_explosion.obj; written by the compiler (class record in Ego_r.pdb and FableWin.pdb). The same bytes as
//   CIntelligentPointer<CThing>'s copy constructor 0x004A9730, which has 19 callers; this one had that name before.
// Which of the two constructors stands here: VC7.1 writes the copy constructor between the converting constructor of pair<CIntelligentPointer<CThing>,long>
//   and the constructor of pair<CIntelligentPointer<CThing>,int>, before __find_if, and the constructor from a pointer behind __find_if and before make_pair.
//   Fable.exe: 0x0080DE90, 0x0080DEC0, 0x0080DEF0, .. 0x0080E060 (__find_if), 0x0080E1A0, .. 0x0080E200 (make_pair).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIsFirstElementEqualTo.h"

#include <new>
// Fidelity: scaffolding, not retail (called by the test only): the class is local to its file, so a user has to stand here for the constructor to be written.
void* Copy_CIsFirstElementEqualTo(void* to, const void* from) { return new (to) CIsFirstElementEqualTo(*(const CIsFirstElementEqualTo*)from); }
