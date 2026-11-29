// NScript::CQ_NewOakValeIntroScript::ManageQuestCoreMarkers() -- walk the hero through the Oakvale intro's quest-core minimap markers: father first; once the hero has 3+ gold and control, move the marker to the book trader (after the tutorial if it shows), once the sweets are given to Theresa, and once the chocolates are given back to the father
// Leaf: ManageQuestCoreMarkers
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DBE4E0, 944 bytes.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, ~CScriptThing 0x004AA840 (out of line except on the gold-wait exit), ~CBaseClass
//   0x0099A2E0, operator delete 0x00BFE9BC; CGameScriptInterface slots 7 NewScriptFrame (+0x1c), 41
//   MsgIsTutorialClickedPast (+0xa4), 72 GetThingWithScriptName (+0x120, CScriptThing by value), 118 DisplayTutorial
//   (+0x1d8), 127 GetHeroGold (+0x1fc), 350 MiniMapAddMarker (+0x578), 352 MiniMapRemoveMarker (+0x580), 394
//   IsHeroControlledByPlayer (+0x628).
// Data: "NOVI_LiveFather" 0x012D8378, "NOVI_BookTrader" 0x012D82D8, "NOVI_Theresa" 0x012D8360, "HUD_ORB_QUEST_CORE"
//   0x01258AB0.
// Layout (retail = Ego_r PDB -0x14): GivenSweets +0x94, GivenTheresaChocs +0x95.
// Shape: the by-value CScriptThing model of the landed WatchForPickpocketing/CheckVictimHit; every wait is the rotated
//   script idiom; ~CScriptThing is plain inline and VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md) expands it only before the first wait, so only
//   that wait's return expands the three destructors inline and every later exit calls 0x004AA840.
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc); HP9 port of the
// local model (RHP8-5). Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
inline bool CScriptThing::operator==(const CScriptThing& other) const { return PImp->IsEqualTo(*other.PImp.Data); }

enum ETutorialCategory { TUTORIAL_CATEGORY_0x13 = 0x13 };   // value 0x13 (enumerator unnamed in the dumps)

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

namespace NScript {
}   // namespace NScript (CScriptBase is global in retail)
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {

class CQ_NewOakValeIntroScript : public CScriptBase { public:
    CGameScriptInterface* GSI;                          // +0x40
    void*                 PMasterData;                  // +0x44
    unsigned char         _pad48[0x4c];
    bool                  GivenSweets;                  // +0x94
    bool                  GivenTheresaChocs;            // +0x95
    void ManageQuestCoreMarkers();
};

void CQ_NewOakValeIntroScript::ManageQuestCoreMarkers()
{
    CScriptThing father = GSI->GetThingWithScriptName("NOVI_LiveFather");
    CScriptThing bookTrader = GSI->GetThingWithScriptName("NOVI_BookTrader");
    CScriptThing theresa = GSI->GetThingWithScriptName("NOVI_Theresa");
    GSI->MiniMapAddMarker(father, "HUD_ORB_QUEST_CORE");
    while (GSI->GetHeroGold() <= 2) {
        GSI->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!GSI->IsHeroControlledByPlayer()) {
        GSI->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    GSI->MiniMapRemoveMarker(father);
    GSI->MiniMapAddMarker(bookTrader, "HUD_ORB_QUEST_CORE");
    if (GSI->DisplayTutorial(TUTORIAL_CATEGORY_0x13)) {
        if (IsActiveThreadTerminating())
            return;
        while (!GSI->MsgIsTutorialClickedPast()) {
            GSI->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
    }
    while (!GivenSweets) {
        GSI->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    GSI->MiniMapRemoveMarker(bookTrader);
    GSI->MiniMapAddMarker(theresa, "HUD_ORB_QUEST_CORE");
    while (!GivenTheresaChocs) {
        GSI->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    GSI->MiniMapRemoveMarker(theresa);
    GSI->MiniMapAddMarker(father, "HUD_ORB_QUEST_CORE");
}
}