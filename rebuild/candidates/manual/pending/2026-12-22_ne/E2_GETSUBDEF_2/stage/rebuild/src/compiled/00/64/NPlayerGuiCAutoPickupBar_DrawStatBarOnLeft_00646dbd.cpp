// NPlayerGui::CAutoPickupBar::DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo& info, const CGraphicDataBank& bank, const C2DVector& pos, const C2DVector& size, const CRGBColour& colour, unsigned char alpha, bool flash) -- advance the auto-pickup queue by the frame time (show the front pickup for the display time, then wait and drop it), point the bar at the front pickup's inventory graphic and count, then draw it as a stat bar
// Leaf: ?DrawStatBarOnLeft@CAutoPickupBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00646DBD, 381 bytes (size TU, frame pointer), `ret 1Ch`; Ego_r.pdb
//   ?DrawStatBarOnLeft@CAutoPickupBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z.
// Callees: list<CAutoPickup>::pop_front 0x00655AA4, CMainGameComponent::PeekDefinitionManager
//   0x00415FBC (catalog "GFGetPreMainMemoryUsed"), CDefinitionManager::GetDef<CObjectDef> 0x0042B040 and
//   CDefClassBase::GetSubDef<CInventoryItemDef> 0x005BADE1 (both the shared template bodies, out of line),
//   CStatBar::DrawStatBarOnLeft 0x00646762; the defs' slot 1.
// Layout: as the landed sibling CAutoPickupBar::AddObject 0x00647511 (state +0x28, pickups list +0x68, CurrentDefIndex +0x6c,
//   WaitingTimeLeft +0x78; the info's display/wait times +0x520/+0x524); CStatBar shown value +0x10, GraphicFrame +0x50;
//   CInventoryItemDef Graphic +0x25 (packed); CMainGameComponent::Get() 0x013B86A0 (+0x24 state, paused byte +0xa4).
// Shape: the countdowns as the landed CMultiStatBar::DrawStatBarOnLeft 0x00646C44 (`t -= frameTime / period`, tested <= 0),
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
#pragma optimize("y", off)
#pragma optimize("s", on)
// GetDef<CThingObjectDef> 0x0042B040: the shared template's text (engine/CDefinitionManager.h) as a strong definition, as this row had one;
// other landed rows still define the symbol strongly.
template <> __declspec(noinline) bool CDefinitionManager::GetDef<CThingObjectDef>(long index, CDefPointer<const CThingObjectDef>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (def.Get()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}

class CGraphicDataBank;
class CEnginePrimitivePrepareInfo { public:
    float FrameTime;                                        // +0x00
};

namespace NPlayerGui {

struct CStatBarInfo {
    unsigned char _pad[0x520];
    float PickupDisplayTime;                                // +0x520
    float PickupWaitTime;                                   // +0x524
};

class CStatBar { public:                                           // vtable pointer +0x00
    CStatBarInfo* m_pInfo;                                  // +0x04
    unsigned char _pad_0x08[0x10 - 0x08];
    float         Value;                                    // +0x10 (the amount the bar shows)
    unsigned char _pad_0x14[0x28 - 0x14];
    long          m_state;                                  // +0x28 (0 showing, 1 waiting, 2 updating, 3 done)
    unsigned char _pad_0x2c[0x50 - 0x2c];
    unsigned long GraphicFrame;                             // +0x50
    unsigned char _pad_0x54[0x68 - 0x54];
    virtual void DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo& info, const CGraphicDataBank& bank, const C2DVector& pos,
                                   const C2DVector& size, const CRGBColour& colour, unsigned char alpha, bool flash);   // 0x00646762
};

class CAutoPickupBar : public CStatBar { public:
    class CAutoPickup { public:                             // 12 bytes (Ego_r.pdb)
        long  DefIndex;                                     // +0
        long  Count;                                        // +4
        float TimeRemaining;                                // +8
    };
    std::list<CAutoPickup> Pickups;                         // +0x68
    long  CurrentDefIndex;                                  // +0x6C
    long  CurrentCount;                                     // +0x70
    float CurrentTimeLeft;                                  // +0x74
    float WaitingTimeLeft;                                  // +0x78
    virtual void DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo& info, const CGraphicDataBank& bank, const C2DVector& pos,
                                   const C2DVector& size, const CRGBColour& colour, unsigned char alpha, bool flash);
};

}
namespace std { template <> void list<NPlayerGui::CAutoPickupBar::CAutoPickup>::pop_front(); }   // 0x00655AA4, called out of line
namespace NPlayerGui {

void CAutoPickupBar::DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo& info, const CGraphicDataBank& bank, const C2DVector& pos,
                                       const C2DVector& size, const CRGBColour& colour, unsigned char alpha, bool flash)
{
    if (!Pickups.empty()) {
        if (m_state == 0) {
            CAutoPickup& pickup = Pickups.front();
            if (!CMainGameComponent::Get()->PeekWorld().IsPaused() && pickup.DefIndex != CurrentDefIndex) {
                CurrentDefIndex = pickup.DefIndex;
                pickup.TimeRemaining = m_pInfo->PickupDisplayTime;
            }
            if (!CMainGameComponent::Get()->PeekWorld().IsPaused()) {
                if ((pickup.TimeRemaining -= info.FrameTime / m_pInfo->PickupDisplayTime) <= 0.0f) {
                    m_state = 3;
                    WaitingTimeLeft = m_pInfo->PickupWaitTime;
                    if (Pickups.empty())
                        CurrentDefIndex = 0;
                }
            }
        } else if (m_state == 1) {
            if (!CMainGameComponent::Get()->PeekWorld().IsPaused()) {
                if ((WaitingTimeLeft -= info.FrameTime / m_pInfo->PickupWaitTime) <= 0.0f) {
                    if (!Pickups.empty())
                        Pickups.pop_front();
                    if (!Pickups.empty())
                        m_state = 2;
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
        GraphicFrame = itemDef->Graphic.BankIndex;
        Value = (float)pickup.Count;
    }
    CStatBar::DrawStatBarOnLeft(info, bank, pos, size, colour, alpha, flash);
}

}