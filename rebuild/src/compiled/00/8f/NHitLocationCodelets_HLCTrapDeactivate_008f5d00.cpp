// NHitLocationCodelets::HLCTrapDeactivate(CThing& thing, const CHitParameters&) -- hit-location codelet: a hit on a trap deactivates it
// Leaf: ?HLCTrapDeactivate@NHitLocationCodelets@@YIXAAVCThing@@ABVCHitParameters@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F5D00, 59 bytes, `ret` (__fastcall: thing in ecx, the hit parameters in edx, unused): the TCI_TRAP
//   bit of UsingComponents tested in place (`test dword ptr [ecx+2Ch],20000000h`: bit 125), then the component map's LowerBound
//   0x0040F020 with the key 0x7D in a stack temporary, end / key check, and CTCTrapBase::ManualDeactivate 0x00787BFE on the found TC.
// Identity: Ego_r.pdb 0x0091B8E0 + FableWin.pdb 0x02AD99A0 ?HLCTrapDeactivate@NHitLocationCodelets@@YIXAAVCThing@@ABVCHitParameters@@@Z; the
//   landed NHitLocations::CHitLocation::StatRegisterClass 0x008162F0 registers it (reloc_bindings.tsv).
// Callees: CThing::HasTC / GetTC (inline, engine/CThing.h: UsingComponents.test, Components.Find(type)->second), CVectorMap<ETCInterfaceType,
//   CTCBase*>::LowerBound 0x0040F020 (bound), CTCTrapBase::ManualDeactivate() 0x00787BFE (?ManualDeactivate@CTCTrapBase@@QAEXXZ, bound).
// Shape: as the landed sibling HLCAutoKill 0x008F5CF0 (namespace NHitLocationCodelets, __fastcall, the parameters as the PDB spells them).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCTrapBase.h"
class CHitParameters;

namespace NHitLocationCodelets {
void __fastcall HLCTrapDeactivate(CThing& thing, const CHitParameters& hit_parameters)
{
    if (thing.HasTC(TCI_TRAP))
        static_cast<CTCTrapBase&>(thing.GetTC(TCI_TRAP)).ManualDeactivate();
}
}