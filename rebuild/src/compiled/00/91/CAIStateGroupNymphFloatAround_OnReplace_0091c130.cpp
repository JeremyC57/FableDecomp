// CAIStateGroup_NymphFloatAround::OnReplace() -- kill the live float target (+0x1c) and clear it, and stop the nymph
// Leaf: ?OnReplace@CAIStateGroup_NymphFloatAround@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// component's flying-around; a default CBrainOutput local is built and released around it (unused).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091C130, length 235 bytes (+ int3 padding).
// Callees: CBrainOutput::CBrainOutput @ 0x00835620, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::Kill(bool)
// @ 0x004C9B80, the converting CIntelligentPointer temporary from 0 (vtable 0x01238C6C): ctor @ 0x00A01B10, SetPItem
// @ 0x00A01B90 (twice), dtor @ 0x00A01C10; CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 0xF5 =
// CTCNymph, bit 21 of the dword at +0x3c), CTCNymph::StopFlyingAround(long) @ 0x0080F870, then the implicit
// ~CBrainOutput inlined: ~CBaseIntelligentPointer @ 0x00A01C10 on +0x40, the CCountedPointer block release at +0x20
// (count, __fastcall destroy, operator delete @ 0x00BFE9BC).
// Shape: the landed AIAction_PumpCombatActions (0x0097D980) CBrainOutput model with its inline counted-pointer dtor.
// No engine header for this class; PFloatTarget is +0x1c.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CTCNYMPH
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/campfire_types.h"
#include "engine/CTCNymph.h"
#include "engine/CAIStateGroup_NymphFloatAround.h"

void CAIStateGroup_NymphFloatAround::OnReplace()
{
    CBrainOutput output;
    if (IS_THING_ALIVE(LimboEffect)) {
        LimboEffect.Get()->Kill(true);
        LimboEffect = 0;
    }
    CTCNymph* nymph;
    if (GetCreature().GetTC(TCI_NYMPH, &nymph))
        nymph->StopFlyingAround(-1);
}
