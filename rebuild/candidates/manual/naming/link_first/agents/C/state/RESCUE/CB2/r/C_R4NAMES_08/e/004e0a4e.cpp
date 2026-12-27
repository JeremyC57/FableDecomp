// public: virtual void __thiscall CBoastingPodiumDef::Copy(CDefClassBase const *)
// Leaf: ?Copy@CBoastingPodiumDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0A4E.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CBoastingPodiumDef.h"

void CBoastingPodiumDef::Copy(const CDefClassBase* src)
{
    *this = *(const CBoastingPodiumDef*)src;
}
