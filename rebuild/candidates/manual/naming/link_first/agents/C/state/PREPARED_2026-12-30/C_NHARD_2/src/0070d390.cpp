// CAnimateThing::UpdateCombinationAnimList(std::list<CAnimSet>& anims, const CAnimateThingUpdate& update) -- takes out the finished sets that have faded out and fades the other finished ones on; then updates every set and fades the unfinished ones in
// Leaf: ?UpdateCombinationAnimList@CAnimateThing@@AAEXAAV?$list@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@ABVCAnimateThingUpdate@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070D390, 370 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The statements are those of the debug build.
// Callees: CWorld::GetFrame 0x0049D870, CAnimSet::Update 0x0070D030, free 0x00BFEA14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATE_CALLEES
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CANIMSET_ANIMATETHING_UPDATE
#include "engine/CAnimateThing.h"
#include "engine/CWorld.h"
#include "engine/GFLimit.h"
#include "engine/GFIsNonZero.h"
#include "engine/GFGetInterpolatedValue.h"

// The debug build calls two small members of CAnimSet here, GetInterpolatedInternalAlpha(1.0f, 0) and SetInternalAlpha(0, alpha, false)
// (0x0070C280 is the second one's own copy). Fable.exe has both expanded, so their statements stand in the text.
void CAnimateThing::UpdateCombinationAnimList(std::list<CAnimSet>& anims, const CAnimateThingUpdate& update)
{
    for (std::list<CAnimSet>::iterator it = anims.begin(); it != anims.end(); ) {
        CAnimSet& anim = *it;
        if (anim.Finished) {
            if (anim.GetChangeAlphaBy() > DELTA_NOTIONAL_ZERO
                && GFGetInterpolatedValue(anim.InternalAlphas[0].LastAlpha, anim.InternalAlphas[0].CurrentAlpha, 1.0f) > DELTA_NOTIONAL_ZERO) {
                float alpha = GFGetInterpolatedValue(anim.InternalAlphas[0].LastAlpha, anim.InternalAlphas[0].CurrentAlpha, 1.0f) - anim.GetChangeAlphaBy();
                GFLimit(alpha, 0.0f, 1.0f);
                anim.InternalAlphas[0].LastAlpha = anim.InternalAlphas[0].CurrentAlpha;
                anim.InternalAlphas[0].CurrentAlpha = alpha;
                anim.FrameInternalAlphasUpdated = CWorld::GetFrame();
                ++it;
            } else {
                it = anims.erase(it);
            }
        } else {
            ++it;
        }
    }
    for (std::list<CAnimSet>::iterator it = anims.begin(); it != anims.end(); ++it) {
        CAnimSet& anim = *it;
        anim.Update(update);
        if (!anim.Finished && anim.GetChangeAlphaBy() > DELTA_NOTIONAL_ZERO) {
            float alpha = GFGetInterpolatedValue(anim.InternalAlphas[0].LastAlpha, anim.InternalAlphas[0].CurrentAlpha, 1.0f) + anim.GetChangeAlphaBy();
            GFLimit(alpha, 0.0f, 1.0f);
            anim.InternalAlphas[0].LastAlpha = anim.InternalAlphas[0].CurrentAlpha;
            anim.InternalAlphas[0].CurrentAlpha = alpha;
            anim.FrameInternalAlphasUpdated = CWorld::GetFrame();
        }
    }
}
