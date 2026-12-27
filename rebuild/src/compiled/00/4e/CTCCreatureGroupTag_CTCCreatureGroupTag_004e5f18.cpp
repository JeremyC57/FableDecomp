// CTCCreatureGroupTag::CTCCreatureGroupTag(CThing* owner) -- base group constructor, zero the tagger UID and frame, own vtable
// Leaf: ??0CTCCreatureGroupTag@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCCreatureGroup(CThing&) (0x004E5C2F, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E5F18, length 35 bytes (size-optimised def/factory module 0x004Dxxxx-
// 0x004Exxxx: unaligned entry, `push dword ptr [esp+8]` pass-through -> #pragma optimize("s", on)).
// Callee: CTCCreatureGroup::CTCCreatureGroup(CThing&) @ 0x004E5C2F (manifest label "CScrollingViewport" is propagated).
// Vtable 0x012432F4 (CTCCreatureGroupTag). Built by Create_CTCCreatureGroupTag 0x004E762D (`new` of 0x38 bytes).
// Shape: initialiser-list scalars are scheduled before the derived vtable store: TaggerUID (+0x28, unsigned __int64:
// two dwords from the shared zero register) then TaggedFrame (+0x30). sizeof 0x38 = 0x34 rounded to the __int64
// alignment.
#define FABLE_RETAIL_KID_EVADE_PASS23
#define FABLE_RETAIL_CTCCREATUREGROUPTAG_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#include "engine/CTCCreatureGroup.h"
#include "engine/CTCCreatureGroupTag.h"
class CCharString; class CThingAICreature; enum ETCInterfaceType;
#pragma optimize("s", on)

class CThing;



CTCCreatureGroupTag::CTCCreatureGroupTag(CThing& owner)
    : CTCCreatureGroup(owner), TaggerUID(0), TaggedFrame(0)
{
}