// Leaf: ?FrameUpdate@CTCTimeAppearanceFade@@UAEXXZ
// GFGetValPositionInLimitsLooping(float value, float start, float end, float minLimit, float maxLimit, float& position) -- position of a value inside a [start, end] window on a looping [minLimit, maxLimit] scale (the window may wrap past maxLimit); false when the value lies outside the window
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00778610, 221 bytes (+ int3 padding), `__fastcall` (the out reference in
//   ecx, the five floats on the stack: `ret 14h`), bool in al. Ego_r.pdb / FableWin.pdb:
//   `?GFGetValPositionInLimitsLooping@@YI_NMMMMMAAM@Z` = bool __fastcall (float, float, float, float, float, float&).
// Callers: CTCTimeAppearanceFade::FrameUpdate 0x007786F0 (landed; three calls on the time of day against the fade
//   windows of CTimeAppearanceFadeDef).
// Shape: a plain window (`start < end`, `test ah,5 ; jp`) answers `(value - start) / (end - start)` when start <= value
//   <= end. A wrapping window builds a numerator and a range from the SAME sum `(end - minLimit) + tail` with
//   `tail = maxLimit - end` -- VC7.1 CSEs the two sums: it keeps `tail` on the x87 stack (`fadd st(1)`), spills the sum
//   once, copies it to the second frame word through eax and pops the dead `tail` -- and then answers
//   `offset / range` for a value in [minLimit, end) and `(value - start) / range` for one in [start, maxLimit].
//   (One shared `range` local alone coalesces into one slot and loses the copy and the kept `tail`: 200 v 221.)
//   (The retail arithmetic is reproduced as compiled; the `maxLimit - end` term and the [minLimit, end) numerator look
//   like a source slip for `maxLimit - start` and `(value - minLimit) + (maxLimit - start)`.)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTIMEAPPEARANCEFADEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTIMEAPPEARANCEFADEDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_GETTIME
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETALPHA
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTimeAppearanceFadeDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

bool __fastcall GFGetValPositionInLimitsLooping(float value, float start, float end, float minLimit, float maxLimit,
                                                float& position)
{
    if (start < end) {
        if (value >= start && value <= end) {
            position = (value - start) / (end - start);
            return true;
        }
        return false;
    }
    float tail = maxLimit - end;
    float offset = (end - minLimit) + tail;
    float range = (end - minLimit) + tail;
    if (value >= minLimit && value < end) {
        position = offset / range;
        return true;
    }
    if (value >= start && value <= maxLimit) {
        position = (value - start) / range;
        return true;
    }
    return false;
}

// 0x007786F0 (thin row CTCTimeAppearanceFade_FrameUpdate_007786f0.cpp)
class CTCTimeAppearanceFade : public CTCBase {
public:
    virtual void FrameUpdate();
};

void CTCTimeAppearanceFade::FrameUpdate()
{
    NGraphicAppearance::CTCGraphicAppearance* appearance = GetParentThing().GetTCGraphicAppearance();
    if (!appearance)
        return;
    const CThingBaseDef* defClass = &GetParentThing().PeekBaseDef();
    CDefPointer<const CTimeAppearanceFadeDef> def;
    if (defClass->GetSubDef(&def)) {
        float time = GetWorld().PeekGameTimeManager().GetTime();
        float position = 0.0f;
        if (GFGetValPositionInLimitsLooping(time, def->FadeInEnd, def->FadeOutStart, 0.0f, 1.0f, position))
            appearance->SetAlpha(0xff);
        else if (GFGetValPositionInLimitsLooping(time, def->FadeInStart, def->FadeInEnd, 0.0f, 1.0f, position))
            appearance->SetAlpha((unsigned char)(long)(position * 255.0f));
        else if (GFGetValPositionInLimitsLooping(time, def->FadeOutStart, def->FadeOutEnd, 0.0f, 1.0f, position))
            appearance->SetAlpha((unsigned char)(long)((1.0f - position) * 255.0f));
        else
            appearance->SetAlpha(0);
    }
}
