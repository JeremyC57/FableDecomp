// Leaf: ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtSchool@@MBE_NXZ
// CAIStateGroup_MinionSitAtSchool::IsStateGroupStillValid() -- the school component's teacher is still alive.
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090FCD0, length 75 bytes (+ int3 padding). Vtable slot 14
// of CAIStateGroup_MinionSitAtSchool (0x0128B674).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined interface lookup, type 0x23 = bit 3 of the bitset
// byte at +0x24), IS_THING_ALIVE<CIntelligentPointer<const CThingPhysical>> @ 0x007EE540 (__fastcall, the
// component's pointer member at +4).
// Shape: `GetInterface(...) && IS_THING_ALIVE(pSchool)` -- the `&&` of two bools returns through
// a full register (`mov eax,1` / `xor eax,eax`) with both misses sharing the false tail. Frame: one `push ecx`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionSitAtSchool.h"

class CTCVillage;
class CTCVillageMember : public CTCBase { public: CTCVillage* GetPVillage() const; };   // 0x007EE540

bool CAIStateGroup_MinionSitAtSchool::IsStateGroupStillValid() const
{
    const CTCVillageMember* member;
    return GetCreature().PeekTC(TCI_VILLAGE_MEMBER, &member) && member->GetPVillage();
}
