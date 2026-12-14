// CTCSpecialAbilities::SetupTurncoatSpell() -- cast turncoat on the hero's current target: a live creature enemy that has a turncoat component which can be, and is not yet, turncoated gets a CTCTurncoatSpell component aimed at it; always returns false
// NF167 (2026-11-20, q4949 / q4988): callee 0x0076D2F0 respelt from the free stand-in AreThingsEnemies(CThing*, CThing*) to the PDB static
//   ?AreThingsEnemies@CTCEnemy@@SI_NABVCThing@@0@Z (Ego_r 0x0077B430 / FableWin 0x02606310) through the shared engine/CTCEnemy.h (the call
//   dereferences both thing pointers; same fastcall registers).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072B160, 247 bytes (plain `ret`).
// Callees: the const interface LowerBound @ 0x004365B0 (interface 8), that component's virtual slot 33 (+0x84, the target
//   thing), AreThingsEnemies(const CThing*, const CThing*) @ 0x0076D2F0 (`__fastcall`), CVectorMap::LowerBound @ 0x0040F020
//   (interface 0x9F = CTCTurncoat), CTCTurncoat::IsTurncoatable @ 0x007C7870, CTCTurncoat::IsTurncoated @ 0x007C7890,
//   CCharString(const char*, long) @ 0x0099EBF0 ("CTCTurncoatSpell" @ 0x0123D1B8), CThing::AddTC(const CCharString&, bool,
//   CTCParamsBase*) @ 0x004C9D60, ~CCharString @ 0x0099EAE0, CTCTurncoatSpell::SetPTarget(CThingCreatureBase*) @ 0x007C6940.
// Layout: Ego_r.pdb CTCSpecialAbilities with the retail 4-byte list: Creature +0x18 (PDB 0x20); retail CThing interface bitset
//   +0x20 (8 = word +0x20 bit 8, 0x9F = word +0x30 bit 31: `test eax,eax ; jns`), map +0x44, ThingTypeFlags +0x6C (8 =
//   creature), dead bit +0x91.
// Shape: nested tests with every exit on the shared `xor al,al`; the lookup keys and the implicit component-name temporary
//   share one frame word.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0072b160 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetupTurncoatSpell@CTCSpecialAbilities@@AAE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCTURNCOAT
#define FABLE_RETAIL_CTCTURNCOATSPELL
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_USE
#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTurncoat.h"
#include "engine/CTCTurncoatSpell.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCEnemy.h"
#include "engine/ThingAlive.h"

bool CTCSpecialAbilities::SetupTurncoatSpell()
{
    const CThing& parent=GetParentThing();
    if (parent.HasTC(TCI_TARGETING)) {
        CThing* target=static_cast<const CTCTargetingBase&>(parent.GetTC(TCI_TARGETING)).GetPTargetedThing();
        if (IS_THING_ALIVE(target) && (target->GetTypeFlags() & 8)
            && CTCEnemy::AreThingsEnemies(GetParentThing(), *target) && target->HasTC(TCI_TURNCOAT)) {
            CTCTurncoat& turncoat=static_cast<CTCTurncoat&>(target->GetTC(TCI_TURNCOAT));
            if (turncoat.IsTurncoatable() && !turncoat.IsTurncoated()) {
                CTCTurncoatSpell* spell=static_cast<CTCTurncoatSpell*>(Creature.AddTC("CTCTurncoatSpell",true,0));
                spell->SetPTarget(static_cast<CThingCreatureBase*>(target));
            }
        }
    }
    return false;
}
