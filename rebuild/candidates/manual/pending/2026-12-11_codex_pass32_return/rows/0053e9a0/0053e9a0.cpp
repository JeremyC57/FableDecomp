// Leaf: ?ProcessEvent@CScrollingViewport@NUISystem@@UAEXW4EEvent@2@@Z
// Retail 0053E9A0. CObserver secondary base slot 1.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_GETEXTENTS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_PASS31_C2DBOXI_SETTL
#define FABLE_RETAIL_C2DBOXI_SETBR
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_CMANAGER_GETMOUSECURSOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_MAP
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CScrollingViewport.h"
#include "engine/NUISystem_CManager.h"
#include "engine/C2DBoxI.h"

namespace NUISystem {
void CScrollingViewport::ProcessEvent(EEvent event)
{
    switch (event) {
    case UI_EVENT_RIGHT_STICK_UP:
        ScrollChildren(false);
        Changed = true;
        break;
    case UI_EVENT_RIGHT_STICK_DOWN:
        ScrollChildren(true);
        Changed = true;
        break;
    case UI_EVENT_MOUSE_MOVEMENT: {
        C2DBoxI position;
        C2DVector target = GetTargetRelativeRenderPosition();
        C2DVector relativeZoom = GetTargetRelativeRenderZoom();
        C2DBoxI mouse_position;
        if (CManager::GetInstance()->GetMouseCursor()) {
            mouse_position.SetTLX(long(CManager::GetInstance()->GetMouseCursor()->GetPosition().X));
            mouse_position.SetTLY(long(CManager::GetInstance()->GetMouseCursor()->GetPosition().Y));
            mouse_position.SetBRX(long(CManager::GetInstance()->GetMouseCursor()->GetPosition().X
                                     + CManager::GetInstance()->GetMouseCursor()->GetSize().X));
            mouse_position.SetBRY(long(CManager::GetInstance()->GetMouseCursor()->GetPosition().Y
                                     + CManager::GetInstance()->GetMouseCursor()->GetSize().Y));
        }
        position.SetTLX(long(target.X + Window.GetTLX() * CManager::GetInstance()->GetUIScale().X));
        const float scale_y = CManager::GetInstance()->GetUIScale().Y;
        position.SetTLY(long(target.Y + Window.GetTLY() * scale_y));
        position.SetBRX(long(position.TLX + Window.GetExtents().X * CManager::GetInstance()->GetUIScale().X));
        position.SetBRY(long(position.TLY + Window.GetExtents().Y * CManager::GetInstance()->GetUIScale().Y));
        if (position.ContainsPoint(mouse_position.GetTLPos()))
            SetPViewportListeningToMouse(this);
        else
            SetPViewportListeningToMouse(0);
        break;
    }
    }
}
}
