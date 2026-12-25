// NThingShot::CTCShotDefinitionDrainLife::CTCShotDefinitionDrainLife(CThing& parent) -- CTCShotDefinitionBase(parent), AmountToHeal = 0.0f, own vtable, null soul-effect pointer
// Leaf: CTCShotDefinitionDrainLife
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCShotDefinitionDrainLife@NThingShot@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCShotDefinitionDrainLife@NThingShot@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB15E, length 45 bytes.
// Callees: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase(CThing*) @ 0x007BF460 (stores vtable
// 0x0126E1A4 = NThingShot::CTCShotDefinitionBase); CIntelligentPointer<CThing>::CIntelligentPointer(CThing*)
// @ 0x004A96F0 (out of line, called with 0).
// Vtable 0x012403F4 = NThingShot::CTCShotDefinitionDrainLife (rtti-vtables.tsv): the chunk label
// "CTCDiceGame" is propagated. PDB CTCShotDefinitionDrainLife (0xb8 bytes): MaxCosAngleToTurn +0xa0,
// MaxAngleToTurn +0xa4, AmountToHeal +0xa8, Speed +0xac, PSoulEffect +0xb0 -- the retail base is 0x9c
// bytes (its HitThingsList vector is 12 bytes, not the PDB's 16), so every member sits 4 lower:
// AmountToHeal +0xa4 (the `fstp`), PSoulEffect +0xac (the `lea ecx`).
// Shape: /Os pass-through base argument; the float initialiser (`fldz ; fstp`) is stored before the
// vtable store with the pointer constructor's `push 0` scheduled between the fld and the fstp.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS3
#define FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
#define FABLE_RETAIL_SHOT_BASE_CTOR_PASS33
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#define FABLE_RETAIL_DRAIN_LIFE_CTOR_PASS33
#define FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"
#pragma optimize("s", on)

namespace NThingShot {

CTCShotDefinitionDrainLife::CTCShotDefinitionDrainLife(CThing& parent)
    : CTCShotDefinitionBase(parent)
    , AmountToHeal(0.0f)
    , PSoulEffect(0)
{
}

}
#pragma optimize("", on)
