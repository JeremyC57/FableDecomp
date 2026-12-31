#ifndef FABLE_ENGINE_NCREATUREMODE_H
#define FABLE_ENGINE_NCREATUREMODE_H
#ifdef FABLE_RETAIL_TARGET_FILTER_ENGAGED_PASS33
// Retail 0085FBC0 and the 0093D800 call both use this reference.
#include "rebuild_abi.h"
class CThing;
namespace NCreatureMode { bool FABLE_FASTCALL IsAbleToBeEngagedInCombat(const CThing&); }
#endif
#ifdef FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_PASS30
#include "fable_compiler.h"
class CThing;
namespace NCreatureMode { bool FABLE_FASTCALL IsAbleToBlock(const CThing&); }
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_UNCONSCIOUS_FLASH_PASS30
#include "fable_compiler.h"
class CThing;
namespace NCreatureMode { bool FABLE_FASTCALL IsUnconscious(const CThing&); }
#endif
#ifdef FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
class CThing;
namespace NCreatureMode { bool FABLE_FASTCALL IsAbleToBeAttacked(const CThing&); }
#endif

// Original Ego_r TPI enum0x191c7; native OnHit compares DAZED67 and SLEEP_BED13.
#ifdef FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
class CThing;
namespace NCreatureMode { bool FABLE_FASTCALL IsToDeflectAllHits(const CThing&); }
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#include "fable_compiler.h"
class CThing;
namespace NCreatureMode {bool FABLE_FASTCALL IsIncapacitated(const CThing&);}
#endif
namespace NCreatureMode { enum EMode {
    MODE_NULL=0,
    MODE_STAND=1,
    MODE_STAND_HAPPY=2,
    MODE_STAND_BORED=3,
    MODE_CARRYING_WEAPON_STAND=4,
    MODE_CARRYING_PLATE_STAND=5,
    MODE_CARRYING_GOODS_STAND=6,
    MODE_SNEAK=7,
    MODE_SIT_CHAIR=8,
    MODE_SIT_BENCH=9,
    MODE_SIT_FLOOR=10,
    MODE_SIT_TAVERN_STOOL=11,
    MODE_BLOCK=12,
    MODE_SLEEP_BED=13,
    MODE_COOK=14,
    MODE_SCARED=15,
    MODE_OUTRAGED=16,
    MODE_CREEPING=17,
    MODE_CHEERING=18,
    MODE_HECKLING=19,
    MODE_SAD=20,
    MODE_ATTRACTED=21,
    MODE_HERO_IMITATION=22,
    MODE_CURIOUS=23,
    MODE_BULLY=24,
    MODE_STRAFE=25,
    MODE_HOVER=26,
    MODE_CONVERSATION=27,
    MODE_STAND_IN_ALL_DIRECTIONS=28,
    MODE_STUNNED=29,
    MODE_UNDERGROUND=30,
    MODE_KNOCKED_DOWN=31,
    MODE_FORCE_PUSHED=32,
    MODE_FISHING=33,
    MODE_CARRYING_GENERIC_BOX=34,
    MODE_BATTLE_CHARGE=35,
    MODE_BERSERK=36,
    MODE_ASSASSIN_RUSH=37,
    MODE_WADING=38,
    MODE_DRINKING_FROM_TANKARD=39,
    MODE_EATING_AT_TABLE=40,
    MODE_HOLD_JUG=41,
    MODE_SERVE_CUSTOMER=42,
    MODE_FILL_JUG=43,
    MODE_DRUNK=44,
    MODE_ARMS_OFF_TABLE=45,
    MODE_HANDS_BOUND=46,
    MODE_SCORPION_KING_TAIL_PLUNGE=47,
    MODE_JACK_OF_BLADES_SUMMON=48,
    MODE_JACK_OF_BLADES_FLOAT=49,
    MODE_JACK_OF_BLADES_FLASH=50,
    MODE_JACK_OF_BLADES_SCREAM=51,
    MODE_JACK_OF_BLADES_VULNERABLE=52,
    MODE_JACK_OF_BLADES_DEATH=53,
    MODE_THUNDER_LIGHTNING_STORM=54,
    MODE_SCORPION_KING_VULNERABLE=55,
    MODE_SCORPION_KING_EXHAUSTED=56,
    MODE_CREATURE_IS_PROJECTILE=57,
    MODE_ROCK_TROLL_VULNERABLE=58,
    MODE_GUILDMASTER_CONCENTRATE=59,
    MODE_GUILDMASTER_POWERUP_HEAL=60,
    MODE_GUILDMASTER_POWERUP_SHIELD=61,
    MODE_GUILDMASTER_POWERUP_SPEED=62,
    MODE_BRIAR_ROSE_CONCENTRATE=63,
    MODE_BRIAR_ROSE_INVULNERABLE=64,
    MODE_BRIAR_ROSE_INTANGIBLE=65,
    MODE_EXPLOSIVE_FORCE_PUSHED=66,
    MODE_DAZED=67,
    MODE_SCREAMER_AGGRESSIVE=68,
    MODE_DRAINED=69,
    MODE_ROLL=70,
    MODE_DRAGON_HOVER=71,
    MODE_DRAGON_SWOOP=72,
    MODE_DRAGON_DEFAULT=73,
    MODE_DRAGON_REAR_UP=74,
    MODE_DRAGON_FIRE_BEAM=75,
    MODE_DRAGON_STRAFE=76,
    MODE_DRAGON_STRAFE_BURNINATE=77,
    MODE_DRAGON_LANDED=78,
    MODE_DRAGON_GET_HIT=79,
    MODE_DRAGON_FLYING=80,
    MODE_INTANGIBLE=81,
    MODE_DRAGON_HOVER_NAPALM_GROUND=82,
    MODE_VULNERABLE=83,
    MODE_UNDERWATER=84,
    MODE_DRAGON_HOVER_CHARGE_UP_NAPALM_GROUND=85,
    MODE_CAGED=86,
    MODE_SCRIPTED=87,
    MODE_BASIC=88,
    MODE_SUMMONER_SUMMON=89,
    MODE_SUMMONER_LIGHTNING_ORB=90,
    MODE_CHARGE_FORCE_PUSH=91,
    MODE_SUMMONER_DIE=92,
    MODE_ICE_TROLL_ICICLE_ASSAULT=93,
    MODE_SCREAMER_SUPER_ATTACK=94,
    MODE_HIT_BY_EPIC_SPELL=95
}; }
#ifdef FABLE_RETAIL_NCREATUREMODE_QUERIES
// Nested opt-in (chunk 1016, row 0x0085FA00): the NCreatureMode thing queries, static `__fastcall` free functions in Ego_r.pdb
// (?IsKnockedDown@NCreatureMode@@YI_NABVCThing@@@Z 0x0085F010, ?IsUnderground@NCreatureMode@@YI_NABVCThing@@@Z 0x0085F120,
// ?IsToEvadeAllHits@NCreatureMode@@YI_NABVCThing@@@Z 0x0085FA00; donor order IsKnockedDown, IsUnderground ... IsToEvadeAllHits).
// Declarations only.
class CThing;
namespace NCreatureMode {
bool __fastcall IsKnockedDown(const CThing& thing);                     // 0x0085F010
bool __fastcall IsUnderground(const CThing& thing);                     // 0x0085F120
bool __fastcall IsToEvadeAllHits(const CThing& thing);                  // 0x0085FA00
}
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_ISABLETOMOVE
// Opt-in (NF433, row 0x00890280 CGameScriptInterface::IsEntityAbleToAttack): Ego_r.pdb / FableWin.pdb ?IsAbleToMove@NCreatureMode@@YI_NABVCThing@@@Z
// (static `__fastcall` free function), out of line in retail at 0x0085F3E0 (the row's `mov ecx,eax ; call`). Declaration only.
class CThing;
namespace NCreatureMode { bool __fastcall IsAbleToMove(const CThing& thing); }   // 0x0085F3E0
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_REMOVEMOVEMENTBLOCKINGMODES
// Opt-in (agent BEH35, 2026-12-07, row 0x0096EE90 CAIStateGroup_MeleeCombatNearby::Update): Ego_r.pdb 0x00834270 + FableWin.pdb 0x02832980
// ?RemoveMovementBlockingModes@NCreatureMode@@YIXAAVCThing@@@Z (static `__fastcall` free function), out of line in retail at 0x0085F600.
// Declaration only.
class CThing;
namespace NCreatureMode { void __fastcall RemoveMovementBlockingModes(CThing& thing); }   // 0x0085F600
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_LIGHTNINGABLE
// Nested opt-in (chunk 2015, row 0x007A0D90 CTCWillLightning::GetTargets): Ego_r.pdb ?IsLightningable@NCreatureMode@@YI_NABVCThing@@@Z, the
// static `__fastcall` thing query out of line at 0x0085FAA0 (landed; `mov ecx,<thing> ; call`, 0x007A0E98 / 0x007A1029). Declaration only.
class CThing;
namespace NCreatureMode {
bool __fastcall IsLightningable(const CThing& thing);                   // 0x0085FAA0
}
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_HERORUN
// Opt-in (bwf1 / agentC2, row 0x00651B04): Ego_r.pdb ?IsAvailableForHeroRun@NCreatureMode@@YI_NABVCThing@@@Z (0x0085F560). Declaration only.
class CThing;
namespace NCreatureMode { bool __fastcall IsAvailableForHeroRun(const CThing& thing); }   // 0x0085F560
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_ISTRANSMOGRIFIED
// Opt-in (e06 audit, rows 0x00805600 CTCTargetingPlayer::FrameUpdate / 0x00803B20 PostProcessTargetedThing): Ego_r.pdb
// ?IsTransmogrified@NCreatureMode@@YI_NABVCThing@@@Z (Ego_r 0x00833030, first of IsTransmogrified, IsUnconscious, GetStunnedEffectCreationPos,
// IsPlayHitResponse, IsRolling = retail 0x0085EE10 / EE40 / EE50 / EE90 / EEB0; FableWin 0x02831D60; Ego_d parameter `thing`), the static
// `__fastcall` thing query out of line at 0x0085EE10 (type 2 and def name != "CREATURE_HERO"). Declaration only.
class CThing;
namespace NCreatureMode {
bool __fastcall IsTransmogrified(const CThing& thing);                  // 0x0085EE10
}
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_PUSHABLEBYHERO_ONE
// Opt-in (row 0x00726340), off by default: ?IsPhysicsPushableByHero@NCreatureMode@@YI_NABVCThing@@@Z of Ego_r.pdb. Declaration only.
class CThing;
namespace NCreatureMode {
bool __fastcall IsPhysicsPushableByHero(const CThing& thing);  // 0x0085FD70
}
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_PUSHABLEBYSELFAVOIDANCE
// Opt-in (hand4d 2026-11-19, row 0x00727220 CApplyAdditionalImpulseIfInCombatAndTooClose::operator()): Ego_r.pdb / FableWin.pdb
// ?IsPhysicsPushableBySelfAvoidance@NCreatureMode@@YI_NABVCThing@@@Z (FableWin 0x02832390), the static `__fastcall` thing query out of
// line at 0x0085FE60 (reloc_bindings; `mov ecx,<thing> ; call`, 0x007272ED). Declaration only.
class CThing;
namespace NCreatureMode {
bool __fastcall IsPhysicsPushableBySelfAvoidance(const CThing& thing);  // 0x0085FE60
}
#endif
#ifdef FABLE_RETAIL_FIRE_RANGED_WEAPON
class CThing;
namespace NCreatureMode{bool FABLE_FASTCALL IsValidRangedWeaponTargetForShooter(const CThing&,const CThing&,float);}
#endif
#endif
