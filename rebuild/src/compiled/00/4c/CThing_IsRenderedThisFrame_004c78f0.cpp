// CThing::IsRenderedThisFrame() const -- a drawable thing with a graphic appearance counts as rendered when the appearance has primitive-update
// reasons pending or resends its primitives every render frame; and (Option S member) CThing::IsFrameUpdated() const, CThing vftable slot 44.
// Leaf: ?IsRenderedThisFrame@CThing@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C78F0, 50 bytes. Callees: CThing virtual slot 27 (+0x6c, ?DrawIsDrawable@CThing@@UBE_NXZ).
// Names: Ego_r.pdb + FableWin.pdb ?IsRenderedThisFrame@CThing@@QBE_NXZ (public const; was the QAE stand-in) and ?IsFrameUpdated@CThing@@UBE_NXZ
//   (public const virtual, slot 44; was the QAE stand-in). The appearance query is the public inline
//   ?IsChanged@CTCGraphicAppearance@NGraphicAppearance@@QBE_NXZ (FableWin, one PDB: debug\thing.obj #41 0x01CF0130, between IsRenderedThisFrame #40
//   and the protected GetUpdatePrimitiveReasons #42 it wraps): engine/NGraphicAppearance_CTCGraphicAppearance.h _SETPRIMITIVE + the new _ISCHANGED.
// Option S unit (agent BEH15, run rs44; GOTCHAS 2026-11-24): retail thing.obj holds both bodies (Ego_r release\thing.obj #24 0x004C9430 and #54
//   0x004C9880; FableWin debug\thing.obj #40 / #192), and IsFrameUpdated inlines IsRenderedThisFrame because both are in that translation unit
//   (/O2 = /Ob2), not because the header marks it inline. This owner holds the two bodies in retail address order; 0x004C7BF0 is its thin row.
// Agent BEH15 port (R522-7): the row-local CThing / CTCGraphicAppearance / CThingBaseDef models are gone (engine/CThing.h
//   FABLE_RETAIL_CTHING_ORIGINAL_VTABLE + _MOREACCESS + _HASBASEDEF, engine/CThingBaseDef.h PeekBaseDef / AlwaysFrameUpdate +0x41 bit 1).
// Shape: PTCGraphicAppearance retail +0x64; on the appearance +0x58 UpdatePrimitiveReasons, +0x59 bit 2 ResendPrimsEveryRenderFrame; the
//   long-returning query feeds the `&&` chain (`movzx eax,cl ; test eax,eax`). IsFrameUpdated: PBaseDef +0x70, ForceFrameUpdate +0x92 bit 3.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETPRIMITIVE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ISCHANGED
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

bool CThing::IsRenderedThisFrame() const
{
    return DrawIsDrawable() && PTCGraphicAppearance && PTCGraphicAppearance->IsChanged();
}

bool CThing::IsFrameUpdated() const
{
    return !HasBaseDef() || PeekBaseDef().AlwaysFrameUpdate || IsRenderedThisFrame() || ForceFrameUpdate;
}
