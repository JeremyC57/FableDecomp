// CTCWillLightning::CLightningBeam::IsTargetValid() const -- a beam stays valid unless its home is alive with a targeting component and
// the beam's target is not what that home targets (an AI creature's script target override first, else the targeted thing)
// Leaf: ?IsTargetValid@CLightningBeam@CTCWillLightning@@QBE_NXZ
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// MC2_WL_1 (2026-12-19): respelt from the local stand-in ?IsTargetValid@CLightningBeam@@QAE_NXZ to the Ego_r.pdb 0x007A5270 / FableWin.pdb
//   0x026B29F0 spelling ?IsTargetValid@CLightningBeam@CTCWillLightning@@QBE_NXZ (the nested class, const), the spelling its caller
//   CTCWillLightning::FrameUpdate 0x007A2640 binds; same bytes. The local CLightningBeam / CTCOwned / IS_THING_ALIVE stand-ins are gone:
//   the beam is the shared engine/CTCWillLightning.h class, the interface-8 component the shared CTCTargetingBase (GetPTargetedThing,
//   slot +0x84) and, for an AI creature (CClass type 1), CTCTargetingAI's inline GetScriptTargetOverride (PScriptTargetOverride +0x40;
//   FableWin's donor calls both after a GetTC<CTCTargetingAI> whose result only feeds a debug assert, so retail ignores it).
// Grade: see STATUS.tsv
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCTARGETINGAI_GETSCRIPTTARGETOVERRIDE
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_FRAMEUPDATE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCTargetingAI.h"
#include "engine/CTCWillLightning.h"

bool CTCWillLightning::CLightningBeam::IsTargetValid() const
{
    if (IS_THING_ALIVE(m_tcpHome)) {
        CTCTargetingBase* targeting;
        if (m_tcpHome->GetTC(&targeting)) {
            const CThing* target;
            if (m_tcpHome->GetType() == 1) {
                CTCTargetingAI* ai;
                m_tcpHome->GetTC(&ai);
                target = (const CThing*)ai->GetScriptTargetOverride();
                if (target == 0)
                    target = targeting->GetPTargetedThing();
            } else {
                target = targeting->GetPTargetedThing();
            }
            if (m_tcpTarget.Get() != target)
                return false;
        }
    }
    return true;
}
