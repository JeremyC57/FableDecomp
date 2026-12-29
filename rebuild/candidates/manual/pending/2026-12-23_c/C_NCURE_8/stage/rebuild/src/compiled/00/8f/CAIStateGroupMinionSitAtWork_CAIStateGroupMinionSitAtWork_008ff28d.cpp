// CAIStateGroup_MinionSitAtWork::CAIStateGroup_MinionSitAtWork() -- the compiler-generated default constructor: base CAIStateGroup_MinionSitOnSeatBase(), then
//   this class's own vtable
// Leaf: ??0CAIStateGroup_MinionSitAtWork@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FF28D, 18 bytes, thiscall, `ret`; no direct caller (no E8 / E9 site targets it in .text; Alloc 0x0090215C expands it).
// Identity: stores own vtable 0x0128B5D4 (RTTI .?AVCAIStateGroup_MinionSitAtWork@@, base chain CAIStateGroup_MinionSitOnSeatBase : CAIStateGroup_UsesSeat :
//   CAIStateGroupBase : CBaseClass); FableWin.pdb ??0CAIStateGroup_MinionSitAtWork@@QAE@XZ (one PDB name set). Callee: CAIStateGroup_MinionSitOnSeatBase::
//   CAIStateGroup_MinionSitOnSeatBase 0x008FF247 (Ego_r.pdb / FableWin.pdb), kept out of line by the base header's _REAL_POWNER.
// Port (agent BEH13, R522-7; NAME_FIXES_QUEUE PRIORITY beh12 0x008FF29F "fix the short landed ctor vftable first"): this row declared its own
//   three-class model (UsesSeat / MinionSitOnSeatBase / MinionSitAtWork with only destructors and a user-declared ctor), so its object emitted a
//   short ??_7CAIStateGroup_MinionSitAtWork (ruling 9 BAD) and a /O2 ??_G copy. Now: engine/CAIStateGroup_MinionSitAtWork.h (new, the Alloc row's
//   PDB model) on the shared base headers' virtual models. R1 (owner, 2026-12-06): Ego_r + FableWin mark this ctor compiler-generated, so the class
//   declares none; this TU emits the implicit ctor's COMDAT (bytes = retail 0x008FF28D) through the helper below.
// TU: retail places the deleting destructor 0x008FF29F right after this ctor, and both are size-optimised: optimize("s") (the ??_G matches only so).
// Fidelity: scaffolding, not retail (ON RULING: no landed precedent for an R1 implicit-ctor COMDAT row). The constructing helper placement-
//   constructs the class, so cl emits the implicit constructor out of line as a pick-any COMDAT (with the vtable and its ??_G); retail's user of
//   that COMDAT is not identified (no call site).
#pragma optimize("s",on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#include <new>
#include "engine/CAIStateGroup_MinionSitAtWork.h"
namespace {
CAIStateGroupBase* ConstructMinionSitAtWork(void* storage) { return new (storage) CAIStateGroup_MinionSitAtWork; }
}

#ifdef _MSC_VER
#pragma optimize("", on)     // ??_G of CIntelligentPointer<CThing> (0x004A9710) is speed code in Fable.exe; VC7.1 gives a template copy the mode at the end of the file
#endif
