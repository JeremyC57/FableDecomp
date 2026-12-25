// CIntelligentPointer<CVillageTaskPatrol>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskPatrol@@@@QAE@PAVCVillageTaskPatrol@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/93/CIntelligentPointer_CIntelligentPointer_0093ed30.cpp: the constructor stores vtable 0x0128B090, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskPatrol@@@@` = CIntelligentPointer<CVillageTaskPatrol>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093ED30, 32 bytes.
// Model: the shared engine/CIntelligentPointer.h (retail branch), as the landed deleting destructor 0x008FEA79 of the same instantiation.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKPATROL
#include "engine/CVillageTaskPatrol.h"
#include "engine/CIntelligentPointer.h"
class CVillageTaskPatrol;
// Fidelity: scaffolding, not retail: the deleting destructor of this instantiation (0x008FEA79) is compiled for size, the other members for speed; VC7.1 gives
// the generated function the mode in force when it reads the next declaration (as engine/CIntelligentPointer.h does for its owners).
template<> inline CIntelligentPointer<CVillageTaskPatrol>::~CIntelligentPointer() { }
template<> inline CIntelligentPointer<CVillageTaskPatrol>::CIntelligentPointer();
#pragma optimize("s", on)
template<> inline CIntelligentPointer<CVillageTaskPatrol>::CIntelligentPointer() { }
FABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<CVillageTaskPatrol>) == 8);
#pragma optimize("", on)

template CIntelligentPointer<CVillageTaskPatrol>::CIntelligentPointer(CVillageTaskPatrol*);
