// CMapInfo::~CMapInfo() -- destroy the members in reverse order (strings / containers, then the counted pointer's inline release)
// Leaf: ??1CMapInfo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0050F910, 73 bytes, thiscall, plain `ret`.
// Identity (probable): its caller is the vector<CMapInfo> resize/erase code 0x0051A6D0 (a direct call: the out-of-line destructor); it destroys SerialiseScript +0x2C, LevelScriptName +0x1C, LevelName +0x18 and releases PMap +0x10 -- Ego_r.pdb CMapInfo, which has ??1CMapInfo@@QAE@XZ; its byte twin 0x00513F60 is unreferenced, so which of the two COMDATs is the destructor is inferred.
// Callees: the members' out-of-line destructors, the count block's deleter and operator delete 0x00BFE9BC.
// Shape (family M103, representative 0x0050F910): the compiler-generated destructor -- the member destruction in reverse
//   declaration order; the counted pointer's `if (Info) { if (--RefCount == 0) { DeleteFunc(Data); delete Info; } } Data =
//   Info = 0;` inline (edi = 0 for the stores).
// Form: the implicit destructor (Ego_r.pdb, FableWin.pdb and Ego_d.pdb flag ~CMapInfo compiler-generated); the class is not polymorphic, so no vftable store.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CMapInfo.h"
#include "stlport/fable_containers.h"
template void std::_Destroy<CMapInfo>(CMapInfo*);           // scaffolding: makes the compiler emit the destructor
