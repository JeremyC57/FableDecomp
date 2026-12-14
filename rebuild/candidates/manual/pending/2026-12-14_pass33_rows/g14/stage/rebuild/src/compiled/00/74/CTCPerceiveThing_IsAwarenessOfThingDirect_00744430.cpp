// CTCPerceiveThing::IsAwarenessOfThingDirect() const -- whether the perceived thing is perceived directly (DirectAwareness +0x30)
// Leaf: ?IsAwarenessOfThingDirect@CTCPerceiveThing@@QBE_NXZ
// Name fix (agentNF24): was the placeholder C_00744430::M (catalog _global::GetCanItemBeQuickAssigned, propagated). Ego_r.pdb and
// FableWin.pdb ?IsAwarenessOfThingDirect@CTCPerceiveThing@@QBE_NXZ; the body `mov al,[ecx+30h]; ret` returns the Ego_r member
// DirectAwareness (+0x30); landed callers 0x009578A0 / 0x00744FB0 / 0x00957DB0 already bind this spelling.
// Flags: /O2 /Oy /W3
// Coordinator fix (pass 33 rows kit g14, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?IsAwarenessOfThingDirect@CTCPerceiveThing@@QBE_NXZ
//   once per user as a pick-any COMDAT; this row defined it strongly, so Codex pass 33 row 0x00745840, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its whole prelude below, comments
//   dropped) and emits the one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; the g05 form).
//   Was: a row-local model and strong definition (7 lines).
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PERCEPTION_AWARENESS_SIZE_COPY
#define FABLE_RETAIL_CENGINEPRIMITIVELINE_INLINE_CTOR
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PERCEIVE_DEBUG_PASS32
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_PLAYER_SIGHT_PAIR_PASS32
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#define FABLE_RETAIL_STEALTH_DRAW
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CEnginePrimitiveText.h"
#include "engine/CEnginePrimitiveLine.h"
#include "engine/CIEngine.h"
#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
CCharString FABLE_FASTCALL GFFloatToCharString(double,long);

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x00744430 is that out-of-line copy). Internal to this TU; never called.
typedef bool (CTCPerceiveThing::*OwnerFn)() const;
OwnerFn ReferenceOwner() { return &CTCPerceiveThing::IsAwarenessOfThingDirect; }
}
