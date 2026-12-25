// CCreatureAction_BlockRespond::CCreatureAction_BlockRespond(const CCreatureAction_BlockRespond&) -- copy constructor: base CCreatureAction_BlockBase(other), own vtable (0x01276084), UseHitPos, HitPos and FaceTargetAtStart copied
// Leaf: ??0CCreatureAction_BlockRespond@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00855E80, length 96 bytes.
// Callees: CCreatureAction_BlockBase::CCreatureAction_BlockBase(const CCreatureAction_BlockBase&) @ 0x00855EE0 (stores vtable
// 0x01275F3C = CCreatureAction_BlockBase; the manifest label "CQuickAccessItemButtonGuiDef" is propagated)
// Shape: the implicit memberwise copy after the base copy and the vtable store: the UseHitPos byte (`mov al`), the
// three dwords of HitPos (C3DVector's memberwise copy constructor: one register per dword), the FaceTargetAtStart
// byte. Names from engine/CCreatureAction_BlockRespond.h (PDB +0x13c/+0x13d/+0x149; retail CCreatureAction_BlockBase
// is 0x124 bytes, so +0x124/+0x125/+0x131 here). The manifest label "CCreatureAction_CastBattleCharge" is rejected:
// the vtable stored is CCreatureAction_BlockRespond's (rtti-vtables.tsv).
// The retail layout is byte-packed (bool members followed by unaligned dwords/vectors: +0x115, +0x125...), as the
// PDB-derived engine headers also declare (#pragma pack(push, 1)); the pragma here reproduces that real layout.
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_BLOCKRESPOND_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BlockRespond.h"
CCreatureAction_BlockRespond::CCreatureAction_BlockRespond(const CCreatureAction_BlockRespond& other)
    : CCreatureAction_BlockBase(other)
    , UseHitPos(other.UseHitPos)
    , HitPos(other.HitPos)
    , FaceTargetAtStart(other.FaceTargetAtStart)
{
}
