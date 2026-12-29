// CEnvironmentThemeDaySetDef::Transfer(CPersistContext& context) -- persist the CEnvironmentThemeDaySetDef's fields (10 typed binary transfers) in the def's own TRANSFER order
// Leaf: ?Transfer@CEnvironmentThemeDaySetDef@@UAEXAAVCPersistContext@@@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00476DC3, 123 bytes, virtual thiscall `ret 4`; size-optimised def TU (unaligned entry, every member address through eax).
// Identity (proven): CEnvironmentThemeDaySetDef::Transfer(CPersistContext&); evidence: slot 18 (the def Transfer slot, as the landed CHeroCombatDef 0x004665B6) of
//   vtable 0x0123360C, whose RTTI type descriptor is .?AVCEnvironmentThemeDaySetDef@@; the Ego_r/FableWin.pdb name sets hold ?Transfer@CEnvironmentThemeDaySetDef@@UAEXAAVCPersistContext@@@Z.
// Label: the manifest's "?Transfer@CEnvironmentThemeDaySetDef@@UAEXAAVCPersistContext@@@Z" agrees; family H058 (one-transfer-per-member bodies, each its own class).
// Callees (CPersistContext's typed transfers): TransferVectorOfSubComponents(vector<CEnvironmentThemeDef>&) 0x00476E3E, Transfer(float&) 0x00431061, Transfer(long&) 0x00431102, Transfer(CRGBColour&) 0x004595A3.
// Layout: Ego_r.pdb CEnvironmentThemeDaySetDef members rebased to retail (def base 4 bytes shorter, each STLport container / CArray 12 bytes, 16 in the PDB); every transferred offset hits the PDB member of the asserted type.
//   The class comes from engine/CEnvironmentThemeDaySetDef.h.
// Shape: context in edi, this in esi, one `lea eax,[esi+N] ; push eax ; mov ecx,edi ; call` per member, the last address formed in place (`add esi,N`).
#pragma optimize("s", on)
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEnvironmentThemeDef.h"
#include "engine/CArray.h"
#include "engine/CRGBColour.h"
#include "engine/CPersistContext.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
void CEnvironmentThemeDaySetDef::Transfer(CPersistContext& context)
{
    context.TransferVectorOfSubComponents(TimeTheme);
    context.Transfer(SunTilt);
    context.Transfer(SunRotate);
    context.Transfer(SunHeight);
    context.Transfer(MoonTilt);
    context.Transfer(MoonRotate);
    context.Transfer(MoonHeight);
    context.Transfer(ColourLookupColumn);
    context.Transfer(EditorColour);
    context.Transfer(FishWeightMult);
}
