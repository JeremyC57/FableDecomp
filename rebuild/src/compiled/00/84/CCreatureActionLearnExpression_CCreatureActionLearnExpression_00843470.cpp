// CCreatureAction_LearnExpression::CCreatureAction_LearnExpression(CThingPlayerCreature&, CThing&) -- the player plays a random loaded "STANDARD_CAST" animation (speeds -1.0/0.0, silent sound pair) to learn an expression from the thing; both kept in intelligent pointers
// Leaf: ??0CCreatureAction_LearnExpression@@QAE@AAVCThingPlayerCreature@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00843470, length 155 bytes, `ret 8`. Vtable 0x0127461C.
// Identity: Ego_r.pdb + FableWin.pdb ??0CCreatureAction_LearnExpression@@QAE@AAVCThingPlayerCreature@@AAVCThing@@@Z (both by reference; the only
//   non-copy ctor in both sets; NAME_FIXES_QUEUE PRIORITY def5, agent DEF). BEH4 run ctorref (2026-12-06): moved off the row-local model onto
//   engine/CCreatureAction_LearnExpression.h (COPY_LIFETIME branch + add-only opt-in _CTOR) and engine/CCreatureActionBase.h (ANIMCTOR: the base
//   ctor 0x00693B30 ??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z and the protected static
//   GetRandomAnimFromName 0x006924B0, both Ego_r.pdb + FableWin.pdb spellings already bound; HEAD bound row-local stand-ins).
// Callees: CCharString(const char*, long) 0x0099EBF0, GetRandomAnimFromName 0x006924B0 (__fastcall), CCreatureActionBase 0x00693B30,
//   ~CCharString 0x0099EAE0, CBaseIntelligentPointer 0x00A01B10 / SetPItem 0x00A01B90 (vtables CIntelligentPointer<CThingPlayerCreature>
//   0x01231C4C, CIntelligentPointer<CThing> 0x01238C6C).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_LEARNEXPRESSION_CTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_LearnExpression.h"

CCreatureAction_LearnExpression::CCreatureAction_LearnExpression(CThingPlayerCreature& player, CThing& learnFrom)
    : CCreatureActionBase(player, -1.0f, 0.0f, GetRandomAnimFromName(player, "STANDARD_CAST"), CSoundPair(), 0, 0)
    , PPlayerCreature(&player)
    , PLearnFromThing(&learnFrom)
{
}
