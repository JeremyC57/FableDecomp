// CEnginePrimitiveManagerWeatherMask::CEnginePrimitiveManagerWeatherMask(void*) -- base CEnginePrimitiveManager(argument) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB6A30, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CEnginePrimitiveManager::CEnginePrimitiveManager ; mov dword ptr [esi],offset CEnginePrimitiveManagerWeatherMask::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x00BACDB0; the compiler then stores this class's vtable (0x012A5780, named
// through rtti-vtables.tsv) and returns `this`. One of 12 bodies of this shape.
// Leaf: ??0CEnginePrimitiveManagerWeatherMask@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Name fix (PLAN3 S2_PMC, Ego_r.pdb / FableWin.pdb): this constructor and its base constructor CEnginePrimitiveManager 0x00BACDB0 take the scene list as
//   `CArray<CEngineScene*>&` (both PDB sets for both); the row passed a stand-in pointer of the same width, so the bytes are unchanged.

#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERWEATHERMASK_IMPLICIT_DTOR
#include "engine/CEnginePrimitiveManagerWeatherMask.h"

CEnginePrimitiveManagerWeatherMask::CEnginePrimitiveManagerWeatherMask(CArray<CEngineScene*>& argument)
    : CEnginePrimitiveManager(argument)
{
}