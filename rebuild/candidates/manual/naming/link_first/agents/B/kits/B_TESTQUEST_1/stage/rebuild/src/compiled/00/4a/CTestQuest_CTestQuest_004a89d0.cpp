// CTestQuest::CTestQuest(const CTestQuest& other) -- copy constructor: the six CCharString members copy-constructed in order and ColourIndex copied
// Leaf: ??0CTestQuest@@QAE@ABV0@@Z
// Retail: Fable.exe @ 0x004A89D0, 87 bytes (+ int3 padding). Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (six times).
// Compiler-generated in retail (EXTRA_RULES, "Extended to copy constructors", the four conditions):
//   1. Ego_r.pdb and FableWin.pdb flag CTestQuest's (const CTestQuest&) constructor compiler-generated (tpi_flags.py, both COMPGEN).
//   2. The retail bytes are a memberwise copy; the class has no vtable, so nothing is stored but the members.
//   3. The implicit constructor of the shared engine/CTestQuest.h is RELOCATION_MATCH here.
//   4. ??0CTestQuest@@QAE@ABV0@@Z is in both PDBs (world.obj).
// Shape: memberwise in declaration order with the source pointer in edi; the ColourIndex dword is copied between the second and third string
// calls. MakeOne and its address only make this unit emit the constructor (a modelling device, not part of retail).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CTestQuest.h"

namespace {
CTestQuest MakeOne(const CTestQuest& other)
{
    return CTestQuest(other);
}
CTestQuest (*const g_make)(const CTestQuest&) = &MakeOne;
}
