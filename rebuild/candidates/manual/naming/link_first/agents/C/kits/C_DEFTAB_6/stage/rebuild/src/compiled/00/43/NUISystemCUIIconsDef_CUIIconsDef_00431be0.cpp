// NUISystem::CUIIconsDef::CUIIconsDef() -- default constructor of a CParentDefClassBase-derived def: CResource base out of line, then the inlined def bases (PDefManager 0, the three flag bits cleared, InstantiationName -1, an empty SubDefInfoMap), then this class's vtable
// Leaf: ??0CUIIconsDef@NUISystem@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00431BE0, 51 bytes (+ int3 padding to 64), thiscall, plain `ret`, returns this.
// Identity (proven): NUISystem::CUIIconsDef::CUIIconsDef() (FableWin.pdb name set: ??0CUIIconsDef@NUISystem@@QAE@XZ); evidence: RTTI of the stored vtable 0x01230F54 is .?AVCUIIconsDef@NUISystem@@ (bases CParentDefClassBase, CDefClassBase, CDefPointeeBase, CResource, CIVCountedPointeeBase); its size slot 20 (0x00431C20) returns 0xBC = Ego_r.pdb CUIIconsDef 0xC0 less 4
// Label: the manifest's "CBlurredAttitudesDef" is propagated (family J048: five byte-similar def constructors; the stored vtable names each class; CBlurredAttitudesDef's own constructor would also build its Attitudes vector).
// Callees: CResource::CResource() 0x009FBEC0 (??0CResource@@QAE@XZ, catalog; it stores the CResource vtable and IVRefCount 1).
// Layout: Ego_r.pdb CDefClassBase (0x25, packed: PDefManager +0x1C, GlobalIndex +0x20, Setup/Template/DefaultValsApplied bits +0x24) and
//   CParentDefClassBase (InstantiationName +0x25, SubDefInfoMap +0x29: retail CVectorMap 0x10 = CArray Data, Compare +0xC, Dirty +0xD);
//   the derived def at natural alignment, so its first member lands at 0x3C (Ego_r +0x40 less the 4 bytes of the larger debug STLport vector).
//   Members per Ego_r.pdb CUIIconsDef (retail offset = Ego_r offset - 4); retail sizeof 0xBC (vtable slot 20).
// Shape: no intermediate vtable stores survive (each inlined base constructor's store is dead before the next); the members are zeroed from
//   one register and the most-derived vtable is stored last.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#include "fable_string.h"
#include "engine/NUISystem_CUIIconsDef.h"
namespace {
// Fidelity: scaffolding, not retail, internal to this TU, never called. VC7.1 writes the compiler-generated constructor with the setting of its first
// user, so FirstUse stands before the pragma; ReferenceConstructor then calls it out of line and makes this object emit it as the pick-any copy its callers have.
void* FirstUse() { return new NUISystem::CUIIconsDef; }
#pragma inline_depth(0)
void* ReferenceConstructor() { return new NUISystem::CUIIconsDef; }
#pragma inline_depth()
}
