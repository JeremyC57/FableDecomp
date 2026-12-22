// CTCTimeAppearanceFade::FrameUpdate() -- fades the owner's graphic appearance with the time of day: opaque between fade-in end and fade-out start, ramping up across the fade-in window and down across the fade-out window, invisible otherwise
// Leaf: ?FrameUpdate@CTCTimeAppearanceFade@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007786F0, 252 bytes (plain `ret`).
// Callees: CDefClassBase::GetSubDef<CTimeAppearanceFadeDef>(CDefPointer<const CTimeAppearanceFadeDef>*) 0x00778900 (on the
//          owner's def class, owner +0x70; this TU, see the stand-in below; manifest label "<CAICreatureWillPowerIndicatorDef>"
//          is propagated); CTCBase::GetWorld() 0x00686A70; GFGetValPositionInLimitsLooping(float, float, float, float,
//          float, float&) 0x00778610 (`__fastcall`: the out position in ecx, five floats on the stack, `ret 14h`);
//          __ftol2 0x00BFEA70; NGraphicAppearance::CTCGraphicAppearance::SetAlpha(unsigned char) 0x004BFAC0; the def's
//          slot 1 on release. Constants: 255.0f 0x01230014, 1.0f 0x0122DED8.
// Layout (retail): CThing PTCGraphicAppearance +0x64 (PDB +0x74), def class +0x70; CWorld::PGameTimeManager +0x1c,
//          CGameTimeManager::Time +0x08; CTimeAppearanceFadeDef FadeInStart +0x28, FadeInEnd +0x2c, FadeOutStart +0x30,
//          FadeOutEnd +0x34 (PDB offsets hold).
// Shape: the def class is fetched into a named local before the def pointer (retail loads it ahead of the sunk `push esi`); the time is a named float local (its frame word is written through eax after the pushes) and the position a
//        zero-initialised local homed in the dead def-out slot; the three window tests are an if/else chain whose
//        arms each push the alpha and join one SetAlpha call; the def release keeps its null test.
// Name fix (PLAN3 S2_SPLIT26D): the callee 0x00778900 is Ego_r.pdb / FableWin.pdb
//   ??$GetSubDef@VCTimeAppearanceFadeDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTimeAppearanceFadeDef@@@@@Z (was the row-local
//   ?GetSubDef@CDefClassBase@@QAE_NPAUCFadeDefPointer@@@Z with a same-TU stand-in body over a made-up FindRef callee). The def side moves onto the
//   shared engine/CTimeAppearanceFadeDef.h (VIRTUAL_MODEL, FadeInStart..FadeOutEnd +0x28..+0x34, the inline StatGetTypeName under
//   ..._TYPENAME_INLINE), CThingBaseDef.h and CDefinitionManager.h, whose visible noinline FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY does the
//   stand-in's job; its pick-any COMDAT is object-identical to the home 0x00778900's.
// TU (strong-copy rows, 2026-12-22): Option S. This file also holds GFGetValPositionInLimitsLooping 0x00778610 (the real body; a stand-in stood here), whose row includes it. Both PDBs
//   put the two in tc_time_appearance_fade.obj. CThing, CTCBase and the time classes come from the shared headers.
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
