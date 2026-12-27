// NThingShot::CTCShotDefinitionNymphFun::OnCollision(ECollideType type, const C3DVector& pos, const C3DVector& normal, CThing* thing) -- the first hit of a living
//   nymph's shot sets off a trap at the place, to which the nymph and its summoned creatures are immune; then the base's version
// Leaf: ?OnCollision@CTCShotDefinitionNymphFun@NThingShot@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Retail: Fable.exe 0x007BDB66, 406 bytes. Slot 28 of the class table 0x01240E3C (CTCShotDefinitionNymphFun).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::GetPItem 0x00A01B50, IS_THING_ALIVE 0x0040DCE0, CThing::GetPos 0x004C73D0, CTCBase::GetWorldMap 0x00686D30,
//   CWorldMap::GetHeightZBelowPos 0x0063E480, CCharString::CCharString 0x0099EBF0, CThingObject::Create 0x00703210, CCharString::~CCharString 0x0099EAE0,
//   CTCTrapBase::SetThingAsImmune 0x0078839A, CTCTrapBase::ManualTrigger 0x00788388, CTCNymph::MakeSummonedCreaturesImmuneToTrap 0x0080F240,
//   NThingShot::CTCShotDefinitionBase::OnCollision 0x007BF510.
// Size mode with a frame pointer (`#pragma optimize("y", off)` and `("s", on)`), as the entry at an odd address and `leave` show.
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
