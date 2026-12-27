// Leaf: ??4CAppearanceModifierDef@@QAEAAV0@ABV0@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN
#define FABLE_RETAIL_APPEARANCE_MODIFIER_GRAPHICS_IMPLICIT_ASSIGN
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"                       // retail def chain (0x25 packed, vtable 0x01230BCC)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"

#include "engine/CAppearanceModifierDef.h"
CAppearanceModifierDef& CAppearanceModifierDef::operator=(const CAppearanceModifierDef& other)
{
    CDefClassBase::operator=(other);
    HideMaterials = other.HideMaterials;
    MorphGraphics = other.MorphGraphics;
    CoversBodyAreaFlags = other.CoversBodyAreaFlags;
    IsRemoveable = other.IsRemoveable;
    HeroSuit = other.HeroSuit;
    SuitPart = other.SuitPart;
    AppearanceType = other.AppearanceType;
    SoundRadiusMultiplier = other.SoundRadiusMultiplier;
    VisibilityMultiplier = other.VisibilityMultiplier;
    ArmourDefIndex = other.ArmourDefIndex;
    OveralProtectionWeighting = other.OveralProtectionWeighting;
    Scariness = other.Scariness;
    Attractiveness = other.Attractiveness;
    Goodstrength = other.Goodstrength;
    return *this;
}
