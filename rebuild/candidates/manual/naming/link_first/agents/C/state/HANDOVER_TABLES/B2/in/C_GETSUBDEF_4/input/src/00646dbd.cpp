// NPlayerGui::CAutoPickupBar::DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo& info, const CGraphicDataBank& bank, const C2DVector& pos, const C2DVector& size, const CRGBColour& colour, unsigned char alpha, bool flash) -- advance the auto-pickup queue by the frame time (show the front pickup for the display time, then wait and drop it), point the bar at the front pickup's inventory graphic and count, then draw it as a stat bar
// Leaf: ?DrawStatBarOnLeft@CAutoPickupBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00646DBD, 381 bytes (size TU, frame pointer), `ret 1Ch`; Ego_r.pdb
//   ?DrawStatBarOnLeft@CAutoPickupBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z.
// Callees: list<CAutoPickup>::pop_front 0x00655AA4, CMainGameComponent::PeekDefinitionManager 0x00415FBC,
//   CDefinitionManager::GetDef<CThingObjectDef> 0x0042B040 and CDefClassBase::GetSubDef<CInventoryItemDef> 0x005BADE1 (both the shared
//   template bodies, out of line, pick-any), CStatBar::DrawStatBarOnLeft 0x00646762; the defs' slot 1.
// Identity: slot 0 of the class table 0x0125A768, whose RTTI name is .?AVCAutoPickupBar@NPlayerGui@@ (stored by the constructor 0x006543FF).
// Layout: the shared classes: CStatBase GuiDef +0x04, OldValue +0x10 (the amount CStatBar::DrawStatBarOnLeft shows), GuiMode +0x28; CStatBar
//   GraphicIndex +0x50; CAutoPickupBar Pickups +0x68, CurrentDefIndex +0x6C, WaitingTimeLeft +0x78; CPlayerGuiDef StatUpdateDisplayDuration
//   +0x520, StatUpdateWaitingDuration +0x524; CInventoryItemDef Graphic +0x25 (packed); CMainGameComponent PWorld +0x24, CWorld Paused +0xA4.
// Shape: the countdowns as the landed CMultiStatBar::DrawStatBarOnLeft 0x00646C44 (`t -= time / duration`, tested <= 0),
//   the paused test repeated per statement; the defs held by CDefPointer locals.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#define FABLE_RETAIL_CINVENTORYITEMDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_PLAYER_GUI_UNIT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
#include "engine/C2DVector.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingObjectDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

namespace std { template <> void list<NPlayerGui::CAutoPickupBar::CAutoPickup>::pop_front(); }   // 0x00655AA4, called out of line
namespace NPlayerGui {

void CAutoPickupBar::DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo& info, const CGraphicDataBank& bank, const C2DVector& pos,
                                       const C2DVector& size, const CRGBColour& colour, unsigned char alpha, bool flash)
{
    if (!Pickups.empty()) {
        if (GuiMode == PLAYER_GUI_OPEN) {
            CAutoPickup& pickup = Pickups.front();
            if (!CMainGameComponent::Get()->PeekWorld().IsPaused() && pickup.DefIndex != CurrentDefIndex) {
                CurrentDefIndex = pickup.DefIndex;
                pickup.TimeRemaining = GuiDef.StatUpdateDisplayDuration;
            }
            if (!CMainGameComponent::Get()->PeekWorld().IsPaused()) {
                if ((pickup.TimeRemaining -= info.Interpolate.Current.GTPredictedTimeSinceLastRenderFrame / GuiDef.StatUpdateDisplayDuration) <= 0.0f) {
                    GuiMode = PLAYER_GUI_CLOSING;
                    WaitingTimeLeft = GuiDef.StatUpdateWaitingDuration;
                    if (Pickups.empty())
                        CurrentDefIndex = 0;
                }
            }
        } else if (GuiMode == PLAYER_GUI_CLOSED) {
            if (!CMainGameComponent::Get()->PeekWorld().IsPaused()) {
                if ((WaitingTimeLeft -= info.Interpolate.Current.GTPredictedTimeSinceLastRenderFrame / GuiDef.StatUpdateWaitingDuration) <= 0.0f) {
                    if (!Pickups.empty())
                        Pickups.pop_front();
                    if (!Pickups.empty())
                        GuiMode = PLAYER_GUI_OPENING;
                }
            }
        }
    }
    if (!Pickups.empty()) {
        CAutoPickup& pickup = Pickups.front();
        CDefPointer<const CThingObjectDef> def;
        CMainGameComponent::Get()->PeekDefinitionManager().GetDef(pickup.DefIndex, &def);
        CDefPointer<const CInventoryItemDef> itemDef;
        def->GetSubDef(&itemDef);
        GraphicIndex = itemDef->Graphic.BankIndex;
        OldValue = (float)pickup.Count;
    }
    CStatBar::DrawStatBarOnLeft(info, bank, pos, size, colour, alpha, flash);
}

}
