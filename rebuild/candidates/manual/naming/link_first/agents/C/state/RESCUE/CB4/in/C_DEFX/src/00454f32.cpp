// CThingVillageDef::CThingVillageDef() -- default constructor of a def whose only constructed member is its CEngineGraphic: the CThingBaseDef base out of line, this class's vtable, then Graphic zeroed (bank index, animation step, render size, additive-alpha flag, type)
// Leaf: ??0CThingVillageDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00454F32, 39 bytes, thiscall, plain `ret`, returns this (a size-optimised /Os def module: unaligned entry).
// Identity (proven): CThingVillageDef::CThingVillageDef() (FableWin.pdb name set: ??0CThingVillageDef@@QAE@XZ); evidence: RTTI of the stored vtable 0x01233334 is .?AVCThingVillageDef@@ (base CThingBaseDef); it zeroes Graphic at +0x70 (Ego_r.pdb CThingVillageDef::Graphic +116)
// Callees: CThingBaseDef::CThingBaseDef() 0x006772D0 (??0CThingBaseDef@@QAE@XZ, FableWin.pdb; it stores the CThingBaseDef vtable 0x0125B664).
// Layout: Ego_r.pdb CThingVillageDef (Graphic +0x70, retail = Ego_r - 4 after the smaller retail CVectorMap); CEngineGraphic is a packed 14-byte class (BankIndex, AnimStep, RenderSizeX, AdditiveAlpha, Type).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL
#define FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS
#define FABLE_RETAIL_CTHINGBASEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CTHINGBASEDEF_DTOR_DECL
#define FABLE_RETAIL_CTHINGVILLAGEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingVillageDef.h"
#pragma optimize("s", on)

CThingVillageDef::CThingVillageDef()
{
}
