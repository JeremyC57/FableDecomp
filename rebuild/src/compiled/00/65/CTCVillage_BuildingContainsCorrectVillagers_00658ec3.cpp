//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CTCVillage::BuildingContainsCorrectVillagers(CThingBuilding* building) -- false when the building is dead, or when a live villager whose home is this building stands outside it, or one living elsewhere stands inside it
//   Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//   Retail: Fable.exe @ 0x00658EC3, 126 bytes (`ret 4`); size TU (unaligned entry; the frame pointer comes from the address of
//   the `building` argument passed by reference): `optimize("s",on)`.
//   Callees: IS_THING_ALIVE<CThingBuilding*>(CThingBuilding* const&) 0x0065D624 (__fastcall); IS_THING_ALIVE(const
//   CIntelligentPointer<CThingAICreature>&) 0x004AB8F0; CBaseIntelligentPointer::GetPItem 0x00A01B50 (x3: the
//   villager, its home building pointer at +0x168, the villager again); CThing::GetPosition() 0x004C73D0 (manifest
//   "CVertexBufferWin32::DoSizeof" is propagated); CThingBuilding::IsPointInside(const C3DVector&) 0x0082D000.
//   Layout: retail CTCVillage VillagePeople +0x2c (bare list head pointer, PDB +0x34); the villager's home building is a
//   CIntelligentPointer<CThingBuilding> at +0x168.
//   Shape: `this` is spilled to the frame (`mov [ebp-4],esi`) and the list end re-read through it; the two mismatch tests
//   share one `xor al,al` exit.
//   Stand-in body (the real one is out of line in retail): it only writes a word through the reference parameter inline, so
//   VC7.1 knows the caller's address-taken local does not escape the call.
//   REWORK (name-fix pass NF30, 2026-11-12): the two IS_THING_ALIVE callees are the real template bodies of engine/ThingAlive.h,
//   kept out of line (FABLE_RETAIL_IS_THING_ALIVE + FABLE_RETAIL_IS_THING_ALIVE_NOINLINE) as the landed 0x0064C869 does:
//   ??$IS_THING_ALIVE@PAVCThingBuilding@@@@YI_NABQAVCThingBuilding@@@Z 0x0065D624 (Ego_r.pdb 0x0069F330 + FableWin.pdb; landed row) and
//   IS_THING_ALIVE<CIntelligentPointer<CThingAICreature> > 0x004AB8F0 (the GetPItem-twice body). They replace the two stand-in
//   bodies (FindRef_free_IS_THING_ALIVE_0 / _1) that only modelled "the reference does not escape".
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00658ec3 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?BuildingContainsCorrectVillagers@CTCVillage@@AAE_NPAVCThingBuilding@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "engine/CThingAICreature.h"
#include "engine/CTCVillage.h"
#include "engine/ThingAlive.h"

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
bool CTCVillage::BuildingContainsCorrectVillagers(CThingBuilding* building)
{
    if (!IS_THING_ALIVE(building)) return false;
    typedef std::list<CIntelligentPointer<CThingAICreature> > Villagers;
    for (Villagers::iterator i=VillagePeople.begin(); i!=VillagePeople.end(); ++i) {
        CIntelligentPointer<CThingAICreature>& villager = *i;
        if (IS_THING_ALIVE(villager)) {
            CThingBuilding* home = villager->GetHomeBuilding();
            bool inside = building->IsPointInside(villager->GetPos());
            if (home == building) {
                if (!inside) return false;
            } else if (inside) return false;
        }
    }
    return true;
}
