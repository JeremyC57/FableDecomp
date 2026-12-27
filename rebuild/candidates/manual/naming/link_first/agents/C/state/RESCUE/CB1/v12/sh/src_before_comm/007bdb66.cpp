// CTCShotDefinitionNymphFun::OnCollision(ECollideType type, const C3DVector& pos, const C3DVector& normal, CThing* other) -- on the first hit by a live shooter with the trap-spawner component (TC 0xF5), spawn its trap object at the hit point (on a live terrain-snapping thing: at that thing, raised one unit and dropped onto the ground below), make the shooter and its summons immune to the trap, trigger it, and mark the shot spent; then the base collision
// Leaf: ?OnCollision@CTCShotDefinitionNymphFun@NThingShot@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0) re-padded by-value maps +8.
// Naming wave 18: the interface-presence stand-in CTCBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe @ 0x007BDB66, 406 bytes (frame-pointer, `leave ; ret 0x10`; unaligned entry = /Os TU).
// Shape: /Os frame-pointer TU (`optimize("y",off)` + `("s",on)`); C3DVector has a user copy ctor and the implicit operator= (the pos copy goes through registers, the GetPos assignment through movsd); the empty name and the shooter's team are named locals in their own block so the team is read before the Create pushes; the trap component is left uninitialised when TC 0x7D is absent.
// Callees: GetPItem 0x00A01B50, IS_THING_ALIVE 0x0040DCE0 (__fastcall), std::bitset::test 0x00410DE0, LowerBound 0x0040F020, CThing::GetPos 0x004C73D0,
//   CTCBase::GetWorldMap 0x00686D30, CWorldMap::GetHeightZBelowPos 0x0063E480, CCharString ctor/dtor, CThingObject::Create 0x00703210 (__fastcall),
//   CTCTrapBase::SetThingAsImmune 0x0078839A / ManualTrigger 0x00788388, MakeSummonedCreaturesImmuneToTrap 0x0080F240 (__fastcall), base OnCollision 0x007BF510
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_HEIGHTZ
#define FABLE_RETAIL_CTCNYMPH_SUMMONED_IMMUNE_TO_TRAP
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#include "fable_string.h"
class CRGBColour;
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCNymph.h"
#include "engine/CNymphDef.h"
#include "engine/CTCTrapBase.h"
#include "engine/CWorldMap.h"
#include "engine/NThingShot_CTCShotDefinitionNymphFun.h"
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 (CThing*)

#pragma optimize("y", off)
#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionNymphFun::OnCollision(ECollideType type, const C3DVector& pos, const C3DVector& normal, CThing* thing)
{
    if (!TrapCreated) {
        if (IS_THING_ALIVE(GetPShooter())) {
            CTCNymph* nymph;
            if (GetPShooter()->GetTC(TCI_NYMPH, &nymph)) {
                long trap_type = nymph->GetNymphDef().ShotTrapType;
                if (trap_type > 0) {
                    C3DVector trap_pos = pos;
                    if (IS_THING_ALIVE(thing) && (thing->GetTypeFlags() & 8)) {
                        trap_pos = thing->GetPos();
                        trap_pos.Z += 1.0f;
                        trap_pos.Z = GetWorldMap().GetHeightZBelowPos(trap_pos);
                    }
                    CThingObject* trap_thing;
                    {
                        CCharString script_name("");
                        long player_number = GetPShooter()->GetPlayerNumber();
                        trap_thing = CThingObject::Create(trap_type, trap_pos, player_number, 0, 0, script_name);
                    }
                    CTCTrapBase* trap;
                    trap_thing->GetTC(TCI_TRAP, &trap);
                    trap->SetThingAsImmune(*GetPShooter());
                    trap->ManualTrigger();
                    CTCNymph::MakeSummonedCreaturesImmuneToTrap(trap);
                    TrapCreated = true;
                }
            }
        }
    }
    CTCShotDefinitionBase::OnCollision(type, pos, normal, thing);
}
#pragma optimize("", on)
