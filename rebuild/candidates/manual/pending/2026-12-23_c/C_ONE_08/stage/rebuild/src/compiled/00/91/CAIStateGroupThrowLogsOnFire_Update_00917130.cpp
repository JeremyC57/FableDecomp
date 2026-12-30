// CAIStateGroup_ThrowLogsOnFire::Update() -- collect the knothole logs, walk to and throw each onto the fire
// Leaf: ?Update@CAIStateGroup_ThrowLogsOnFire@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x00917130.
// Name fix (agentNF7 2026-11-10): the local CBaseIntelligentPointer stand-in replaced by the shared engine/CIntelligentPointer.h (Ego_r.pdb CBaseIntelligentPointer: GetPItem returns CBaseObject*, SetPItem takes CBaseObject*, virtual dtor), so the calls bind the PDB spellings.
#include "fable_compiler.h"
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
// NF49 (round 7): the AI state-group base and the manager come from the shared headers (were local CAIStateGroupBase /
// CDefinitionManager models): the manager accessor 0x008FCFB0 is the protected const
// ?PeekDefinitionManager@CAIStateGroupBase@@IBEABVCGameDefinitionManager@@XZ (Ego_r.pdb / FableWin.pdb; engine/CAIStateGroupBase.h
// _MEMBERS + _PEEKDEFINITIONMANAGER + _PROTECTED), was a made-up GetPDefinitionManager returning CDefinitionManager*; the nested
// CAIFilterBase is the header's (_FILTER, which needs the _AIACTIONS forward enums); GetDefGlobalIndexFromName 0x009AD410 is
// engine/CDefinitionManager.h's const member, reached through CGameDefinitionManager.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER_PROTECTED
#include <stdlib.h>
class CTCBase;
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"   // CBaseIntelligentPointer 0x00A01B10 / ~ 0x00A01C10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 (Ego_r.pdb)
// CIntelligentPointerThing = the shared CIntelligentPointer<CThing> (engine/CIntelligentPointer.h).
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_MoveGoodsBase.h"
namespace { extern CCharString LOG_DEF_NAME; }      // "OBJECT_KNOTHOLE_LOG_MOVEABLE"
namespace { extern CCharString PICK_UP_ANIM_NAME; }      // "ST_WORK_GET_CRATE"
namespace { extern CCharString HOLDING_LOG_ANIM_NAME; }      // "ST_HOLDING_CRATE"
namespace { extern CCharString PUT_LOG_IN_BONFIRE_ANIM_NAME; }      // "ST_WORK_PUT_CRATE"

class CTCCarrying { public:                            // interface 0x46
    CThing* GetThingInPrimarySlot() const;            // 0x006A1440
};
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
class CAnimationEntry;
#include "engine/CThingCreatureBase.h"
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                  // +0x18
};
struct CAIStateGroup_ThrowLogsOnFire : CAIStateGroup_MoveGoodsBase {
private:
    class CThingObject* GetPNearestFreeLogPile() const;                      // 0x00917050
    class CThingObject* GetPNearestBonfire() const;                      // 0x009170B0
public:
    virtual void Update();
};

void CAIStateGroup_ThrowLogsOnFire::Update()
{
    CThing* pile = (CThing*)GetPNearestFreeLogPile();
    if (pile == 0) {
        Terminate();
        return;
    }
    CThing* fire = (CThing*)GetPNearestBonfire();
    if (fire == 0) {
        Terminate();
        return;
    }
    const CTCCarrying* carrying;
    PBrain->PCreature->PeekTC(TCI_CARRYING, &carrying);
    if (carrying->GetThingInPrimarySlot() == 0) {
        PeekDefinitionManager().GetDefGlobalIndexFromName(LOG_DEF_NAME);
        (void)&PBrain->PCreature->GetAnimFromName(HOLDING_LOG_ANIM_NAME, 0);
        std::vector<const CCharString*> getAnims;
        getAnims.push_back(&PICK_UP_ANIM_NAME);
        bool failed = !FetchGoods(CIntelligentPointer<CThing>(pile), 3.5f, getAnims, CAIFilterBase(), 0);
        if (failed) {
            Terminate();
            return;
        }
    }
    {
        std::vector<const CCharString*> putAnims;
        putAnims.push_back(&PUT_LOG_IN_BONFIRE_ANIM_NAME);
        PlaceGoods(CIntelligentPointer<CThing>(fire), 4.0f, putAnims, CAIFilterBase(), 0);
        Terminate();
    }
}