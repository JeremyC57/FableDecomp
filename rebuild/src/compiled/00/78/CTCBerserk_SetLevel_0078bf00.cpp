// CTCBerserk::SetLevel() -- load the berserk tuning for the current spell level from the def: the duration in frames (rounded up) and the damage, scale and rumble parameters
// Leaf: ?SetLevel@CTCBerserk@@AAEXXZ
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078BF00, length 187 bytes (+ int3 padding). No calls.
// Globals: the frames-per-second counter 0x01375550.
// Layout: engine/CTCBerserk.h (FABLE_RETAIL_CTCBERSERK_CTOR branch: Timer +0x0C, MaxIncreaseInStrength +0x18, BerserkDamageToMe +0x24,
// BerserkDamageToEnemy +0x28, BerserkScale +0x2C, RumbleLevel +0x30 .. RumbleDecay +0x3C, SpellLevel +0x44, PDef +0x68) and
// engine/CSpecialAbilitiesBerserkDef.h (the per-level STLport vectors BerserkDuration +0x7C, BerserkDamageToEnemyMultiplier +0x88,
// BerserkDamageToMeMultiplier +0x98, MaxIncreaseInStrength +0xA4, BerserkScale +0xB0, RumbleLevel / RumbleSmoothness / RumbleAttack /
// RumbleDecay +0xF0 / +0xFC / +0x108 / +0x114), read through operator[] (the first pointer).
// Shape: the frame count is the engine's inline-asm ceiling helper over fps * Duration[level]; PDef and SpellLevel are re-read
// after the asm barrier for the eight per-level copies (the def pointer in edx, level*4 in eax).
#pragma optimize("y", off)
// Retail-asm: 0x0078BF2A..0x0078BF44 `fld [ebp-10h] ; fadd [ebp-0Ch] ; fistp dword ptr [ebp-4] ; fild [ebp-4] ; fsub [ebp-8] ; fstp [ebp-14h] ; mov eax,[ebp-10h] ; cmp eax,[ebp-14h] ; jne ; dec dword ptr [ebp-4]` -- the engine's inline-assembly ceiling helper expanded in place (0.5f / 1.0f stored as frame constants, a bare dword fistp into a named long, the bit compare and `jne ; dec dword ptr` in the same 10-instruction block: rasm1 family (b)). VC7.1 emits no bare dword fistp from C++ (`(long)x` calls __ftol2, /QIfist gives `fistp qword`, /arch:SSE2 cvttss2si: rasm1 probe family (a)); the result is read back by C++ after the block.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongCeil.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// NF549 (2026-11-30; item 3, class move R522-7): was ?SetLevel@CTCBerserk_Methods@@QAEXXZ (a row-local `_Methods` carrier with row-local
//   CSpecialAbilitiesBerserkDef / CMainGameComponent models and a GetDef() cast of PDef_Object); now the private member engine/CTCBerserk.h
//   declares (FABLE_RETAIL_CTCBERSERK_CTOR) on the landed ctor 0x0078C210's preamble (which calls it), with the typed PDef.
//   Ego_r.pdb / FableWin.pdb ?SetLevel@CTCBerserk@@AAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#define FABLE_RETAIL_CTCBERSERK_CTOR
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_TOTALSTAT
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_FLOURISH
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/EHeroExperienceStatCategory.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CSpecialAbilitiesBerserkDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCCombat.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCBerserk.h"
#include "engine/GFFloatToLongCeil.h"

void CTCBerserk::SetLevel()
{
    Timer = GFFloatToLongCeil(CMainGameComponent::GetConstantFPS() * PDef->BerserkDuration[SpellLevel]);
    BerserkDamageToMe = PDef->BerserkDamageToMeMultiplier[SpellLevel];
    BerserkDamageToEnemy = PDef->BerserkDamageToEnemyMultiplier[SpellLevel];
    MaxIncreaseInStrength = PDef->MaxIncreaseInStrength[SpellLevel];
    BerserkScale = PDef->BerserkScale[SpellLevel];
    RumbleLevel = PDef->RumbleLevel[SpellLevel];
    RumbleSmoothness = PDef->RumbleSmoothness[SpellLevel];
    RumbleAttack = PDef->RumbleAttack[SpellLevel];
    RumbleDecay = PDef->RumbleDecay[SpellLevel];
}
