// CThing::operator new(unsigned int size, bool flag) -- allocate a thing's storage through the global operator new once the thing manager accepts the allocation (null otherwise)
// Respell (agent BEH10, landing beh9_b3 ruling 2): the callee at 0x00A36F70 is CClassFactory::CanAllocateClassInfo(bool) const (CThingManager's
//   base), was the made-up ?CanAllocateThing@CThingManager@@QAE_N_N@Z (TABLE_CHANGES.tsv replaces that binding). Bytes unchanged.
//   R522-7 (agent BEH11): CClassFactory / CThingManager come from engine/CClassFactory.h (new add-only opt-in
//   FABLE_RETAIL_CCLASSFACTORY_CANALLOCATECLASSINFO) and engine/CThingManager.h's retail branch, not from local classes.
// Leaf: ??2CThing@@KIPAXI_N@Z
// Unit (agent BEH13, landing beh10_rsA ruling 2, landing beh11_rsP ruling 4): owner row of the Thing.cpp unit {0x004C7380 operator new,
//   0x004CA1D0 CThing::Create, 0x004CD4D0 CThing::Alloc}. FableWin.pdb: `CThing::operator new` is not marked inline (S_FRAMEPROC flags empty)
//   and sits in Mod 0373 debug\thing.obj beside `CThing::Alloc` (marked inline) and `CThing::Create`; retail 0x004CA1D0 and 0x004CD4D0 both
//   expand operator new inline, so their bodies are compiled in this TU (option S: 0x004CA1D0 / 0x004CD4D0 are thin rows that include this
//   file). Alloc is in-class in engine/CThing.h (FABLE_RETAIL_CTHING_ALLOC_INCLASS, AUTH30 R2 / nf88 form); Create and the protected ctor
//   0x004C9030 come from CThing.h (add-only FABLE_RETAIL_CTHING_CREATE / _CLASSTYPE_CTOR; ConstructFromParams from _CONSTRUCTFROMPARAMS), not
//   from a row-local CThing model (the port of HEAD 0x004CA1D0's local model, landing beh11_rsP ruling 4).
// Naming wave 18: the global stand-in g_pThingManager (0x013B8A1C) is the private static CThing::PCurrentThingManager, read through the inline
//   static accessor GetPCurrentThingManager() as retail code outside CThing does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C7380, length 48 bytes (34 + int3 padding), __fastcall (ecx = size, edx = flag), plain `ret`.
// Identity: Ego_r.pdb `??2CThing@@KIPAXI_N@Z` (protected static __fastcall operator new(unsigned int, bool)); the 22 callers
// are thing constructions (0x0052xxxx, 0x0083xxxx, 0x006AC923). The catalog "operator_new" is right but unscoped.
// Callees: the thing manager's bool(bool) query @ 0x00A36F70 (thiscall on CThing::GetPCurrentThingManager() 0x013B8A1C, landed name; its
// retail body is a folded `mov al,1 ; ret 4`, so the member's own name is not recoverable from the bytes -- named by
// effect), the global operator new @ 0x00BFEB22.
// Shape: size is kept in esi across the query; the flag is pushed straight from edx.
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_CANALLOCATECLASSINFO
#define FABLE_RETAIL_CTHINGMANAGER
#include "engine/CThingManager.h"                   // CThingManager : CClassFactory (RTTI, offset 0); CanAllocateClassInfo from the CClassFactory.h opt-in

void* __cdecl operator new[](unsigned int size);  // 0x00BFEB22, the MSVCR71 operator new[] import (retail calls new[], not the scalar thunk 0x00BFEA1A)

#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_ALLOC_INCLASS
#define FABLE_RETAIL_CTHING_CREATE
#define FABLE_RETAIL_CTHING_CONSTRUCTFROMPARAMS
#include "engine/CThing.h"

void* __fastcall CThing::operator new(unsigned int size, bool flag)
{
    if (CThing::GetPCurrentThingManager()->CanAllocateClassInfo(flag))
        return ::operator new[](size);
    return 0;
}

// 0x004CA1D0 CThing::Create(long defIndex, long player, long map, bool levelPersistent) (Ego_r.pdb ?Create@CThing@@SIPAV1@JJJ_N@Z, static
//   __fastcall, `ret 8`): `new (false) CThing(15)` (operator new expanded, the null-checked construction), then
//   `if (thing && thing->ConstructFromParams(...)) return thing; return 0;` -- the failure path does not delete the thing.
CThing* __fastcall CThing::Create(long defIndex, long player, long map, bool levelPersistent)
{
    CThing* thing = new (false) CThing(15);
    if (thing && thing->ConstructFromParams(defIndex, player, map, levelPersistent))
        return thing;
    return 0;
}

// 0x004CD4D0 CThing::Alloc() is defined in the class (FABLE_RETAIL_CTHING_ALLOC_INCLASS).
// Fidelity: scaffolding, not retail. CThingManager::InitThingTypes 0x00522A20 takes Alloc's address in its own TU; the helper below does the
//   same here, so this TU (the one that defines operator new) emits the in-class Alloc (a pick-any COMDAT, GOTCHAS nf88 / nf387).
namespace {
typedef CClass* (__fastcall *ThingAllocFn)();
ThingAllocFn GetThingAlloc() { return &CThing::Alloc; }
}
