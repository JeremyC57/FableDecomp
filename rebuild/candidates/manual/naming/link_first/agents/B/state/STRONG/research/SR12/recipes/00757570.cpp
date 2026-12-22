// Leaf: ?Update@CWound@CTCWound@@QAEXAAVCTCTextureDecal@@@Z
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWOUND_CWOUND
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCWound.h"

#pragma auto_inline(off)
float CTCWound::CWound::GetWoundStrength() const
{
    if (Duration < (unsigned long)Desc.TotalDuration)
    {
        if (Desc.FadeToScarDuration > 0)
        {
            if (Duration < (unsigned long)Desc.FadeToScarDuration)
                return 1.0f - (float)Duration / Desc.FadeToScarDuration;
        }
        else
            return 1.0f - (float)Duration / Desc.TotalDuration;
    }
    return 0.0f;
}

float CTCWound::CWound::GetScarStrength() const
{
    if (Duration < (unsigned long)Desc.TotalDuration && Desc.FadeToScarDuration > 0)
    {
        if (Duration > (unsigned long)Desc.FadeToScarDuration)
        {
            float sinceFade = (float)(Duration - Desc.FadeToScarDuration);
            float scarTime = (float)(Desc.TotalDuration - Desc.FadeToScarDuration);
            float t = sinceFade / scarTime;
            return (1.0f - t) * (1.0f - Desc.PermanentScarStrength) + Desc.PermanentScarStrength;
        }
        return (float)Duration / Desc.FadeToScarDuration;
    }
    return Desc.PermanentScarStrength;
}
#pragma auto_inline(on)

void CTCWound::CWound::Update(CTCTextureDecal& decals)
{
    if (++Duration >= (unsigned long)Desc.TotalDuration)
    {
        if (!(Desc.PermanentScarStrength > 0.0001f))
            Dead = true;
        if (HadUpdate)
            return;
    }
    if (Desc.WoundTextureIndex)
        UpdateDecal(decals, WoundTextureDecalEntryID, Desc.ReplacingTextureIndex, Desc.WoundTextureIndex, GetWoundStrength());
    if (Desc.WoundBumpMapIndex)
        UpdateDecal(decals, WoundBumpDecalEntryID, Desc.ReplacingBumpMapIndex, Desc.WoundBumpMapIndex, GetWoundStrength());
    if (Desc.ScarTextureIndex)
        UpdateDecal(decals, ScarTextureDecalEntryID, Desc.ReplacingTextureIndex, Desc.ScarTextureIndex, GetScarStrength());
    if (Desc.ScarBumpMapIndex)
        UpdateDecal(decals, ScarBumpDecalEntryID, Desc.ReplacingBumpMapIndex, Desc.ScarBumpMapIndex, GetScarStrength());
    HadUpdate = true;
}
