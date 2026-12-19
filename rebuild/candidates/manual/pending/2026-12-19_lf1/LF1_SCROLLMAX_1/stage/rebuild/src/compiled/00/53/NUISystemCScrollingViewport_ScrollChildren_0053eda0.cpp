// NUISystem::CScrollingViewport::ScrollChildren(bool) -- scroll the viewport's children one step: take the step from the front end's description offset (or the viewport's own speed), negated when scrolling up; build the on-screen window box; ask every active child how far it can still scroll and keep the largest; clamp the step to it (unless the front end says to skip the clamp) and move every active child by it
// Leaf: ?ScrollChildren@CScrollingViewport@NUISystem@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053EDA0, length 880 bytes, ret 4 (virtual, ?ScrollChildren@CScrollingViewport@NUISystem@@UAEX_N@Z).
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2 (__fastcall); NUISystem::CManager GetDescriptionScrollingOffset 0x0041CF40,
// GetUIScale 0x0041CF47 (C2DVector by hidden pointer), GetDescriptionScrollingToMax 0x0041CF2C (the +0xc8 flag); CComponent virtuals slot 25
// (+0x64) GetRenderPosition, slot 33 (+0x84) ChangeTargetPositionDelta, slot 88 (+0x160) CanScroll, slot 98 (+0x188) IsAllowedToScroll (shared NUISystem_CComponent.h; the old local view called slot 33 ChangePositionDelta).
// Layout: the shared NUISystem headers (CScrollingViewport : CViewport, CComponent, CManager with the LF1 DESCRIPTIONSCROLLING opt-in);
// Children / FakeChildren, ScrollingSpeed +0x174, Window C2DBoxF +0x178, PScrollBar +0x188,
// PScrollBarOutside +0x18c. Float pool: -1.0f 0x0122DEE0, 0.2f immediate.
// Port (LF1 link-first, 2026-12-19): retyped from a row-local view onto the shared headers, in the style of the landed sibling
//   0x0053F1C0 CScrollingViewport::Update; the +0xc8 flag getter is the PDB NUISystem::CManager::GetDescriptionScrollingToMax (was the
//   descriptive IsScrollUnclamped).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_GETEXTENTS
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_DESCRIPTIONSCROLLING
#define FABLE_RETAIL_STLP_MAP
#include <math.h>
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CScrollingViewport.h"
#include "engine/NUISystem_CScrollBar.h"
#include "engine/NUISystem_CManager.h"
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
using namespace NUISystem;
void CScrollingViewport::ScrollChildren(bool up)
{
    float delta;
    if (CManager::GetInstance()->GetDescriptionScrollingOffset() != -1.0f) {
        delta = up ? -CManager::GetInstance()->GetDescriptionScrollingOffset() : CManager::GetInstance()->GetDescriptionScrollingOffset();
    } else if (up) {
        delta = -ScrollingSpeed;
    } else {
        delta = ScrollingSpeed;
    }
    C2DBoxF window_to_use;
    window_to_use.TLX = Window.GetTLX() * CManager::GetInstance()->GetUIScale().X + GetRenderPosition().X;
    window_to_use.TLY = Window.GetTLY() * CManager::GetInstance()->GetUIScale().Y + GetRenderPosition().Y;
    window_to_use.BRX = Window.GetExtents().X * CManager::GetInstance()->GetUIScale().X + window_to_use.TLX;
    window_to_use.BRY = Window.GetExtents().Y * CManager::GetInstance()->GetUIScale().Y + window_to_use.TLY;
    float scroll = 0.0f;
    unsigned long count;
    for (count = 0; count < Children.size(); ++count) {
        if (Children[count]->IsAllowedToScroll() && Children[count].Get() != PScrollBar && Children[count].Get() != PScrollBarOutside) {
            C2DVector position = Children[count]->GetRenderPosition();
            float allowed_offset = Children[count]->CanScroll(up, window_to_use);
            if (fabs(scroll) < fabs(allowed_offset))
                scroll = allowed_offset;
        }
    }
    for (count = 0; count < FakeChildren.size(); ++count) {
        if (FakeChildren[count]->IsAllowedToScroll()) {
            C2DVector position = FakeChildren[count]->GetRenderPosition();
            float allowed_offset = FakeChildren[count]->CanScroll(up, window_to_use);
            if (fabs(scroll) < fabs(allowed_offset))
                scroll = allowed_offset;
        }
    }
    if (!CManager::GetInstance()->GetDescriptionScrollingToMax()) {
        if (fabs(scroll) > fabs(delta))
            scroll = delta;
    }
    for (count = 0; count < Children.size(); ++count) {
        if (Children[count]->IsAllowedToScroll() && Children[count].Get() != PScrollBar && Children[count].Get() != PScrollBarOutside)
        {
            C2DVector move(0.0f, scroll);
            Children[count]->ChangeTargetPositionDelta(move, 0.2f, false);
        }
    }
    for (count = 0; count < FakeChildren.size(); ++count) {
        if (FakeChildren[count]->IsAllowedToScroll())
        {
            C2DVector move(0.0f, scroll);
            FakeChildren[count]->ChangeTargetPositionDelta(move, 0.2f, false);
        }
    }
}
