// Leaf: ?DrawPreparePrimitivesForRendering@CTCBetting@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CBETTINGDEF
#define FABLE_RETAIL_CTCBETTING
#define FABLE_RETAIL_CTCBETTING_GETBET
#define FABLE_RETAIL_CTCBETTING_DRAWPREPARE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBettingDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CStatBar.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTCBetting.h"

extern CDisplayManager* GPDisplayManager;

void CTCBetting::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    CDefPointer<const CBettingDef> def;
    if (CTCAIScratchpad::BettingActive) {
        if (GetParentThing().PeekBaseDef().GetSubDef(&def)) {
            NPlayerGui::CStatBar::DrawStatBoxWithText(info, BetHandles,
                                C2DVector(def->BetX * GPDisplayManager->GetRenderTargetDimensions().X,
                                          def->BetY * GPDisplayManager->GetRenderTargetDimensions().Y),
                                CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetBet(), 0, 0xff, false);
            NPlayerGui::CStatBar::DrawStatBoxWithText(info, MoneyHandles,
                                C2DVector(def->MoneyX * GPDisplayManager->GetRenderTargetDimensions().X,
                                          def->MoneyY * GPDisplayManager->GetRenderTargetDimensions().Y),
                                CPlayerGui::PeekGuiDef().StatBoxGoldGraphic, GetPlayersMoney(), 0, 0xff, true);
        }
    }
}
