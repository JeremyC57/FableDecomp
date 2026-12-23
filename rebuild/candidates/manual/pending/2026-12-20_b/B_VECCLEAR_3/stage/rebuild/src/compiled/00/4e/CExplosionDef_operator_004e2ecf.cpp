// CExplosionDef::operator=(const CExplosionDef&) -- def copy: the CDefClassBase part, then the fields in declaration order; returns *this
// Leaf: ??4CExplosionDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E2ECF, 135 bytes; size TU
// Identity: reached through the 5-byte jump 0x004E2ECA in slot 19 (Copy) of the class table 0x012425F4 of CExplosionDef.
// Callees: CDefClassBase::operator= 0x00431F10, vector<CExplosionRing>::operator= 0x004E2F56.
// Form: engine/CExplosionDef.h; RumbleStrength and RumbleLength are its members of the Ego_r.pdb enums EQuakeStrength and EQuakeLength.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CEXPLOSIONDEF_MEMBERS
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#define FABLE_RETAIL_CEXPLOSIONDEF_ASSIGN_DECL
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CExplosionDef.h"

CExplosionDef& CExplosionDef::operator=(const CExplosionDef& other)
{
    CDefClassBase::operator=(other);
    Damage = other.Damage;
    ExplosionRadius = other.ExplosionRadius;
    FireDamage = other.FireDamage;
    ExplosionLifeTime = other.ExplosionLifeTime;
    DamageFalloffWithRadius = other.DamageFalloffWithRadius;
    ExplosionBlendSmall = other.ExplosionBlendSmall;
    ExplosionBlendLarge = other.ExplosionBlendLarge;
    ExplosionReplacementBlendSmall = other.ExplosionReplacementBlendSmall;
    ExplosionReplacementBlendLarge = other.ExplosionReplacementBlendLarge;
    SecondsBeforeEffectReplacement = other.SecondsBeforeEffectReplacement;
    ExplosionRadiusSmall = other.ExplosionRadiusSmall;
    ExplosionRadiusLarge = other.ExplosionRadiusLarge;
    ExplosionRings = other.ExplosionRings;
    ExplosionShouldKnockdown = other.ExplosionShouldKnockdown;
    CauseFireEffectOnHitCreatures = other.CauseFireEffectOnHitCreatures;
    CausesRumble = other.CausesRumble;
    RumbleStrength = other.RumbleStrength;
    RumbleLength = other.RumbleLength;
    return *this;
}
