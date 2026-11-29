// Leaf: ?DatabaseSerialise@CPSCSingleSprite@NParticleEngine@@UAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@2@@Z
// Flags: none
#define FABLE_RETAIL_CPSCSINGLESPRITE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTBLEND
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_SPRITE_DATABASE_UPDATE_PARAM_PASS31

#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CRGBCOLOUR_CTOR4_INITIALISE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#include "engine/CPersistTraits.h"
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY
#include "engine/CPersistContext.h"
#undef FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#include "engine/CPSCSingleSprite.h"
#include "engine/CParticleUpdateParameters.h"
#include "engine/CSymbolMap.h"
#include "engine/CParticleEmitterManager.h"
#include "engine/NParticleEngine_CEmitterDatabaseSerialiseInfo.h"
namespace NParticleEngine {
void CPSCSingleSprite::DatabaseSerialise(CPersistContext& context, const CEmitterDatabaseSerialiseInfo& info)
{
    CPSCSplineBase::DatabaseSerialise(context, info);
    if (context.IsSaving()) {
        CCharString sprite_name;
        const CSymbolMap::CSymbolInfo* psprite_symbol_info =
            info.GraphicSymbols.FindFirstSymbolWithVal("EEngineGraphic", SpriteBankIndex);
        if (psprite_symbol_info)
            sprite_name = psprite_symbol_info->EntryName;
        context.Transfer("SpriteName", sprite_name);
        CCharString trail_name;
        const CSymbolMap::CSymbolInfo* ptrail_symbol_info =
            info.GraphicSymbols.FindFirstSymbolWithVal("EEngineGraphic", TrailBankIndex);
        if (ptrail_symbol_info)
            trail_name = ptrail_symbol_info->EntryName;
        context.Transfer("TrailName", trail_name);
        context.Transfer("PositionParam", PositionParam);
    } else {
        CCharString sprite_name;
        context.Transfer("SpriteName", sprite_name);
        if (info.GraphicSymbols.SymbolExists(sprite_name))
            SpriteBankIndex = info.GraphicSymbols.GetSymbolSLONG(sprite_name);
        else
            SpriteBankIndex = 0;
        CCharString trail_name;
        context.Transfer("TrailName", trail_name);
        if (info.GraphicSymbols.SymbolExists(trail_name))
            TrailBankIndex = info.GraphicSymbols.GetSymbolSLONG(trail_name);
        else
            TrailBankIndex = 0;
        CCharString temp;
        context.Transfer("PositionParam", temp);
        PositionParam = MAKE_UPDATE_PARAM_FROM_BASE(0, temp);
    }
    {
        bool temp = ForceAnimationTime;
        context.Transfer("ForceAnimationTime", temp, false);
        ForceAnimationTime = temp;
    }
    context.Transfer("AnimationTimeSecs", AnimationTimeSecs);
    context.Transfer("StartRenderSize", StartRenderSize);
    context.Transfer("EndRenderSize", EndRenderSize);
    context.Transfer("StartColour", StartColour, CRGBColour(0xff, 0xff, 0xff, 0xff));
    context.Transfer("MidColour", MidColour, CRGBColour(0xff, 0xff, 0xff, 0xff));
    context.Transfer("EndColour", EndColour, CRGBColour(0xff, 0xff, 0xff, 0xff));
    context.Transfer("UseStartColour", UseStartColour, true);
    context.Transfer("UseMidColour", UseMidColour, false);
    context.Transfer("UseEndColour", UseEndColour, true);
    context.Transfer("BlendMode", BlendMode, GetParticleEmitterManager().GetDefaultBlendMode());
    context.Transfer("BlendOp", BlendOp, GetParticleEmitterManager().GetDefaultBlendOp());
    context.Transfer("TrailBlendMode", TrailBlendMode, 4L);
    context.Transfer("TrailBlendOp", TrailBlendOp, GetParticleEmitterManager().GetDefaultBlendOp());
    {
        bool temp = FaceMe2D;
        context.Transfer("FaceMe2D", temp, false);
        FaceMe2D = temp;
    }
    {
        bool temp = FaceMe3D;
        context.Transfer("FaceMe3D", temp, false);
        FaceMe3D = temp;
    }
    {
        bool temp = CrossedSprites;
        context.Transfer("CrossedSprites", temp, false);
        CrossedSprites = temp;
    }
    context.Transfer("InitialAngle", InitialAngle);
    context.Transfer("SpriteAlignment", SpriteAlignment);
    {
        bool temp = RotateAroundCentre;
        context.Transfer("RotateAroundCentre", temp, false);
        RotateAroundCentre = temp;
    }
    context.Transfer("NoCrossedSprites", NoCrossedSprites);
    context.Transfer("FadeInEndInteger", FadeInEndInteger);
    context.Transfer("FadeOutBeginInteger", FadeOutBeginInteger);
    {
        bool temp = AlphaFadeEnable;
        context.Transfer("AlphaFadeEnable", temp, false);
        AlphaFadeEnable = temp;
    }
    context.Transfer("AlphaFadeMinimum", AlphaFadeMinimum);
    {
        bool temp = SizeFadeEnable;
        context.Transfer("SizeFadeEnable", temp, false);
        SizeFadeEnable = temp;
    }
    context.Transfer("SizeFadeMinimum", SizeFadeMinimum);
    {
        bool temp = SelfIlluminating;
        context.Transfer("SelfIlluminating", temp, false);
        SelfIlluminating = temp;
    }
    context.Transfer("TrailWidth", TrailWidth);
    context.Transfer("MaxTrailLength", MaxTrailLength);
    {
        bool temp = StayWithEmitter;
        context.Transfer("StayWithEmitter", temp, false);
        StayWithEmitter = temp;
    }
    context.Transfer("UsePosition", UsePosition, true);
    context.Transfer("UseSplinePoints", UseSplinePoints, false);
}
}