// NCreatureMode::CModeScorpionKingVulnerable::~CModeScorpionKingVulnerable()
// Leaf: ??1CModeScorpionKingVulnerable@NCreatureMode@@UAE@XZ
// NF542 (2026-11-30; item 1, F539-7): this TU also emits retail's own CModeScorpionKingVulnerable ctor (0x008D8120) for the vtable it needs. That body was
//   STRONG (EQ, 203 B); it becomes `__declspec(noinline) inline` (NF540-3 / NF535-1: pick-any), kept emitted by an anonymous-namespace inline_depth(0) use (without a use the inline ctor, its vtable and this leaf vanish: the demote
//   probe dropped every symbol of the object), so the copy is pick-any and
//   reads EQ at 0x008D8120, beside the self row's own pick-any copy (unit 008d8120). Leaf raw-equal (115 B).
// Retail: 0x008E3A20, 115 bytes, thiscall.
// Flags: none
// Evidence: FableWin.pdb 0284D450; native RTTI slot 0 at 0128582C calls this body.
#define FABLE_RETAIL_CMODESCORPIONKINGVULNERABLE_PASS22_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // 0x0041CCE4 as in Fable.exe
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // 0x004D6915 as in Fable.exe
#include "engine/ETCInterfaceType.h"
#include "engine/NCreatureMode_CModeScorpionKingVulnerable.h"
#include <new>                                         // placement new (the scaffolding use below)

// The original constructor materialises the implicit destructor COMDAT.
// Carried constructor: 0x008D8120; audited separately.
__declspec(noinline) inline NCreatureMode::CModeScorpionKingVulnerable::CModeScorpionKingVulnerable(CThing& thing)
    : CModeStandBase(thing), Filter("VULNERABLE")
{
    PCreature = (CThingCreatureBase*)&thing;
}

namespace {
// Fidelity: scaffolding, not retail (NF542; the NF535-1 / NF537-3 / NF540 W3 form, as 0x00550A70): this internal, never-called use makes
//   VC7.1 emit the constructor (and with it the vtable and this leaf) as a pick-any COMDAT, so the copies are one symbol at link. That retail compiled it inline is not proven (DEBT).
#pragma inline_depth(0)
void EmitCModeScorpionKingVulnerableConstructor(void* where, CThing& thing)
{
    new (where) NCreatureMode::CModeScorpionKingVulnerable(thing);
}
#pragma inline_depth()
}
