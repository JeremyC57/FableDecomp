// Leaf: ??0CCreatureAction_BlockRespond@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@J@Z
// CCreatureAction_BlockRespond::CCreatureAction_BlockRespond(CThingCreatureBase&, const C3DVector&, long) -- block response at a known hit position
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe @ 0x00855B90, 80 bytes, thiscall `ret 0Ch`, this in eax.
// Identity (proven): the body stores vtable 0x01276084 = CCreatureAction_BlockRespond (RTTI, rtti-vtables.tsv) after calling
// the CCreatureAction_BlockBase constructor 0x00855AF0; Ego_r.pdb has the two BlockRespond constructors
// ??0CCreatureAction_BlockRespond@@QAE@AAVCThingCreatureBase@@0J@Z and ...@AAVCThingCreatureBase@@ABVC3DVector@@J@Z, and
// this one copies a 12-byte C3DVector argument into HitPos (+0x125) and sets UseHitPos (+0x124) -- the C3DVector overload.
// The neighbouring row 0x00855AF0 is the BlockBase constructor, 0x00855CF0 the class's IsOverrideableByActionOfSamePriority.
// Label correction: catalog "_gapscan::sub_00855b90".
// Callees: 0x00855AF0 ??0CCreatureAction_BlockBase@@QAE@AAVCThingCreatureBase@@0JJ@Z (Ego_r.pdb).
// Layout: engine/CCreatureAction_BlockRespond.h agrees (UseHitPos +0x124, HitPos +0x125 packed, FaceTargetAtStart +0x131),
// and with its constructors switch it derives from CCreatureAction_BlockBase (0x124 bytes in retail).
// Shape: the creature is passed twice and the action code 150 (0x96) between them and the blow strength; then the vtable
// store, UseHitPos = true, the member-wise C3DVector copy (user copy constructor, pack(1) in retail), FaceTargetAtStart = false.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_BLOCKRESPOND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BLOCKRESPOND_VIRTUAL_MODEL
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_CONSTRUCTORS
#define FABLE_RETAIL_CCREATUREACTION_BLOCKRESPOND_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BlockRespond.h"
CCreatureAction_BlockRespond::CCreatureAction_BlockRespond(CThingCreatureBase& creature, const C3DVector& hitPos, long blowStrength)
    : CCreatureAction_BlockBase(creature, creature, 150, blowStrength)
    , UseHitPos(true)
    , HitPos(hitPos)
    , FaceTargetAtStart(false)
{
}
