// Naming (NF491 sr491): self ?AddTorchToVillage@CTCVillage@@QAEXPAVCThing@@@Z -> ?AddTorchToVillage@CTCVillage@@QAEXAAVCThing@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CTCVillage::AddTorchToVillage(CThing* torch) -- append the torch to the village's torch list and point its village-member component (interface 35) at this village
//   Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad24[0x20] removed.
//   Naming wave 18: the interface-presence stand-in CBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
//   Retail: Fable.exe @ 0x006592E2, 124 bytes (`ret 4`); size TU (unaligned entry): `optimize("s",on)`.
//   Callees: CBaseIntelligentPointer<CThing>::CBaseIntelligentPointer(CThing*) 0x004A96F0; list<CBaseIntelligentPointer<CThing>>::push_back
//   (const CBaseIntelligentPointer<CThing>&) 0x004BA4E0 (manifest "Std_Vector_Push_Back_SmartPtr" is a gap-scan name);
//   CBaseIntelligentPointer::GetPItem 0x00A01B50; std::bitset<>::test(size_t) const 0x00410DE0 (the thing's interface
//   bitset at +0x20, bit 35); CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (inlined GetTC, key homed
//   in the dead `torch` argument slot); CTCVillageMember::SetPVillage(CTCVillage*) 0x007EE270;
//   CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10.
//   Layout: retail CTCVillage VillageTorches +0x30 (bare list head pointer, PDB +0x40); retail CThing: bitset +0x20, interface
//   map +0x44.
//   Shape: `T* member = 0; if (HasTC(35)) member = GetTC(35);` preloads the ebx zero (declared before the GetPItem call, which it precedes); `this` is spilled to [ebp-4] for the
//   SetPVillage argument.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006592e2 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddTorchToVillage@CTCVillage@@QAEXAAVCThing@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: expand HasTC but keep the retail bitset test call at +36.
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_VILLAGE_ADD_TORCH_PASS33
#include "engine/CTCVillage.h"
#include "engine/CThing.h"
#include "engine/CTCVillageMember.h"

#pragma optimize("s", on)
void CTCVillage::AddTorchToVillage(CThing& torch)
{
    CIntelligentPointer<CThing> pointer(&torch);
    VillageTorches.push_back(pointer);
    CTCVillageMember* member = 0;
    pointer.Get()->GetTC(&member);
    member->SetPVillage(this);
}
#pragma optimize("", on)
