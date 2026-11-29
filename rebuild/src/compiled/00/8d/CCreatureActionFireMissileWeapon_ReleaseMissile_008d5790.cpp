// CCreatureAction_FireMissileWeapon::ReleaseMissile -- return held weapon, detach its loaded missile, play firing animation, select shot definition.
// Leaf: ?ReleaseMissile@CCreatureAction_FireMissileWeapon@@AAEXPAPAVCThing@@0AAJ@Z
// Flags: /Gr
// Plan phase 5 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the local map's pointer members Start/Finish are the header CArray base's begin() / end() (STLport vector start +0 / finish +4) re-padded by-value maps +4.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail008D5790,316bytes; parameters CThing** missile,CThing** weapon,long* shot preserve incoming outputs on skipped branches.
// Header port (HP1, 2026-11-29; item 2 of brief HP1, C31W hold of 0x008D5AA0): ReleaseMissile is the shared inline body of
//   engine/CCreatureAction_FireMissileWeapon.h (opt-in FABLE_RETAIL_MISSILE_RELEASE_BODY_PASS31, the text Codex pass 31's companion
//   008D5790 compiles; PerformAction 0x008D5AA0 needs it visible), so this object, the single registered owner of 0x008D5790, emits it as a
//   pick-any COMDAT like 0x008D5AA0's copy instead of a strong definition (Codex SEPARATE_OWNER_LINK.tsv: LNK2005 in both link orders).
//   The opt-in set is Codex's companion's (C31W work/units/008d5790/new_src.cpp) with the body opt-in added.
#define FABLE_RETAIL_CTCWEAPON_GETMISSILELOADCARRYSLOT
#define FABLE_RETAIL_CTCWEAPON_GETCREATEDSHOTDEFGLOBALINDEX
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_FIREMISSILEWEAPON
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_SETLOADED
#define FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
#define FABLE_RETAIL_CTCMULTIARROW_RELEASESHOT
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISABLETOBEDEFLECTED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
#include "rebuild_abi.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCMultiArrow.h"
#include "engine/CTCSolidToThing.h"
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"
#include "engine/NThingShotHelpers.h"
#include "engine/CTCAnimatingObject.h"
#define FABLE_RETAIL_MISSILE_RELEASE_BODY_PASS31
#include "engine/CCreatureAction_FireMissileWeapon.h"
#include "engine/CWorld.h"

namespace {
// Fidelity: scaffolding, not retail: ReleaseMissile is private, so its address is the template argument of an explicit instantiation
//   (names in an explicit instantiation are not access-checked); the instance's member returns it, so this object emits the header's inline
//   body as a pick-any COMDAT. Internal to this TU (anonymous namespace); never called.
typedef void (CCreatureAction_FireMissileWeapon::* TReleaseStep)(CThing**, CThing**, long&);
template <TReleaseStep P> struct TReleaseStepRef { static TReleaseStep Get() { return P; } };
template struct TReleaseStepRef<&CCreatureAction_FireMissileWeapon::ReleaseMissile>;
}
