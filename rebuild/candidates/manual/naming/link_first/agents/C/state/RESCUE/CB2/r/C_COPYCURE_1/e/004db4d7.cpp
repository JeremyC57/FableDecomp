// CTCLightningOrb::CTCLightningOrb(CThing& owner) -- construct the lightning orb component: CTCBase(owner), the PParent and PTarget intelligent pointers, a null PDef, Timer and LifeTime -1, NumFramesForSplineTraversal 1, a null PSpline
// Leaf: ??0CTCLightningOrb@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB4D7, length 83 bytes.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x2).
// Vtables: CTCLightningOrb @ 0x01240A2C, CIntelligentPointer<CThing> @ 0x01238C6C (cached in ebx for both members).
// Shape: as the CTCLightningNode constructor (0x004E6D17): a size-optimised TU (pass-through argument push,
// `or dword ptr [..],0FFFFFFFFh` for -1, the vtable constant in ebx), inline CIntelligentPointer constructors, and initialisers in
// declaration order sharing the `xor eax,eax` zero.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCLIGHTNINGORB_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCLightningOrb.h"

template <> CCountedPointer<NBBBMaths::CLinearSpline>::~CCountedPointer();   // 0x004D76B8

CTCLightningOrb::CTCLightningOrb(CThing& owner)
    : CTCBase(owner), Timer(-1), LifeTime(-1), NumFramesForSplineTraversal(1)
{
}
