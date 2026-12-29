// CTCVillage::~CTCVillage() -- detach every live villager from this village (village-member interface 35, SetPVillage(0)), then destroy the members in reverse order and chain to the CTCBase destructor
// Leaf: ??1CTCVillage@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065B598, length 325 bytes; size TU (unaligned entry): `optimize("s",on)`.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50; IS_THING_ALIVE<CThing*> (__fastcall) 0x0040DCE0;
//   std::bitset<>::test(size_t) const 0x00410DE0 (the thing's interface bitset at +0x20); CVectorMap<ETCInterfaceType,
//   CTCBase*>::LowerBound 0x0040F020 (inlined GetTC, key homed in the IS_THING_ALIVE temporary's slot);
//   CTCVillageMember::SetPVillage(CTCVillage*) 0x007EE270; ~CBaseIntelligentPointer 0x00A01C10; the member containers'
//   destructors (catalog labels "CActiveFile::OnReadFinished" are propagated): list<CIntelligentPointer<CThing>> 0x004B8940,
//   list<CIntelligentPointer<CThingMarker>> 0x0065F300, the set<long> tree destructor 0x004AC140, the six task lists 0x006605FA .. 0x0066066D,
//   list<CIntelligentPointer<CThingTrackNode>> 0x0065F22C, list<CIntelligentPointer<CThingObject>> 0x0065F1FA,
//   list<CIntelligentPointer<CThingAICreature>> 0x00512890, list<CIntelligentPointer<CThingBuilding>> 0x0065F1C8;
//   CTCBase::~CTCBase 0x00686830 (manifest "~CChunkedFileChunk" is propagated).
// Layout: Ego_r.pdb has 12-byte lists; the retail STLport lists are the bare 4-byte head
//   pointer (as in the landed AddTorchToVillage 0x006592E2: VillageTorches +0x30) and the set is 12 bytes, so retail is
//   VillageBuildings +0x28 .. VillageDummies +0x74 and PDB-0x8c from Initialised (PDef +0x94, GuardFollowingPlayer +0xBD,
//   GuardWarningHero +0xDC; the landed OnKill 0x0065B0B4 uses the same -0x8c shift).
// Classes: all from the shared headers.
// Shape: the villager walk re-reads the list head for the end test; the member pointer is uninitialised when the
//   interface is absent (retail calls SetPVillage on the stale [ebp-8]); the CDefPointer release is inline
//   (`dec [ecx+4] ; jne ; call [eax+4]` then `and [edi],0`).
// Run erase (2026-12-08): PlayersCrimes (Ego_r set<long,std::less<long>,std::allocator<long> >, retail +0x64) is the shared STLport
//   std::set<long> of stlport/fable_map.h: the implicit ~set calls the tree destructor, so the
//   call at 0x0065B654 binds ??1?$_Rb_tree<long,...> 0x004AC140 by its STLport spelling.
//   FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY keeps the tree destructor declared only, so this /Os TU references the /O2 COMDAT 0x004AC140
//   instead of emitting its own /Os copies of ~_Rb_tree / _M_erase (pick-any NEQ at 0x004AC140 / 0x004A9CB0 otherwise).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_SECURITY_SWEEP_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCVILLAGE_VSLOTS
#define FABLE_RETAIL_CTCVILLAGE_VSLOTS3
#define FABLE_RETAIL_CTCVILLAGE_MIRROREDCRIMES
#define FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS
#define FABLE_RETAIL_GUARD_CRIMINAL_UPDATE_PASS29
#include "fable_compiler.h"
#include "rebuild_abi.h"
class CTCBase;
class CBaseObject;
class CTCVillage;

#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#define FABLE_RETAIL_CTCVILLAGE_PEOPLE_LIST_DTORS_SPEED_BODY   // the same for the list of the people (0x005142E0, 0x00512890)
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCVillageMember.h"
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCVillage.h"
#pragma optimize("s", on)   // the opt-ins above end in the command-line mode; this row and its end-of-TU copies are size-mode

CTCVillage::~CTCVillage()
{
    for (std::list<CIntelligentPointer<CThingAICreature> >::iterator it = VillagePeople.begin(); it != VillagePeople.end(); ++it) {
        CThing* person = (*it).Get();
        if (IS_THING_ALIVE(person)) {
            CTCVillageMember* member;
            person->GetTC(&member);
            member->SetPVillage(0);
        }
    }
}
