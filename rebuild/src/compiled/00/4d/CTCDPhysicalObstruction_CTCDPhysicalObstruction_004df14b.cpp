// CTCDPhysicalObstruction::CTCDPhysicalObstruction(CThing* parent) -- CTCDriverBase(parent), own vtable, empty ignore list, three null primitive handles
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Leaf: ??0CTCDPhysicalObstruction@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDriverBase(CThing&) (0x00771200, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DF14B, length 91 bytes.
// Callees: CTCDriverBase::CTCDriverBase(CThing&) @ 0x00771200; CBaseClass::CBaseClass @ 0x0099A2D0 (x3, the
// base of each CEnginePrimitiveHandle, vtable 0x01231710).
// Vtable 0x01241C0C = CTCDPhysicalObstruction, 0x0122F598 = CEnginePrimitiveHandle (rtti-vtables.tsv).
// PDB CTCDPhysicalObstruction: StartPos +0x0c, EndPos +0x18 (C3DVector, trivial constructors: no stores),
// LifeTimer +0x24 and Radius +0x28 (left uninitialised), ThingsToIgnoreObstruction (vector) +0x2c,
// line1/line2/line3 (CEnginePrimitiveHandle) +0x3c/+0x44/+0x4c in the PDB; the retail vector is 12 bytes so
// the handles sit at +0x38/+0x40/+0x48 (the `lea edi` offsets).
// Shape: /Os pass-through base argument; the derived vtable store first, then the vector's inline
// constructor (three zero stores through ebp), then each handle's inline default constructor: the
// CBaseClass call, the handle vtable (kept in ebx across the three) and the null CIVCountedPointer.
#include "fable_compiler.h"
// TU: the compiler writes the implicit destructor 0x004E160C and the deleting destructor 0x004E15F0 beside the class table; both are thin rows of this file or have their own.
// The shared handle in place of a local model without a destructor body: that model left a copy of ~CEnginePrimitiveHandle 0x0041C4A0 here that released nothing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_VT_CTCDPHYSICALOBSTRUCTION
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCDPhysicalObstruction.h"
#pragma optimize("s", on)
extern template std::vector<CIntelligentPointer<CThing> >::~vector();     // 0x004406D0

CTCDPhysicalObstruction::CTCDPhysicalObstruction(CThing& parent_thing)
    : CTCDriverBase(parent_thing)
{
}
