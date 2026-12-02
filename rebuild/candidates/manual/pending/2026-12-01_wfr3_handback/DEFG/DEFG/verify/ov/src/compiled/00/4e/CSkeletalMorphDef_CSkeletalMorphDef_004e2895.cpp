// CSkeletalMorphDef::CSkeletalMorphDef() -- the default constructor of the header class: the out-of-line CSubDefClassBase() 0x0044C0C0, this class's
//   vftable 0x012429EC, then the members default-constructed: SkeletalMorphs (+0x28, CArray<CDefString>: the STLport vector's three zero stores)
// Leaf: ??0CSkeletalMorphDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E2895, thiscall. Identity: stores vtable 0x012429EC, RTTI .?AVCSkeletalMorphDef@@ : CSubDefClassBase;
//   Ego_r.pdb / FableWin.pdb ??0CSkeletalMorphDef@@QAE@XZ.
// Port (wfh5 F-WH4-DEFS-5; unit with the scalar deleting destructor 0x004E3DEF): the implicit constructor VC7.1 emits for the shared
//   header class (engine/CSkeletalMorphDef.h under FABLE_RETAIL_CSKELETALMORPHDEF_VIRTUAL_DECLS). This TU also emits the class's vftable and
//   ??_GCSkeletalMorphDef@@UAEPAXI@Z, which is the row 0x004E3DEF (an include of this file, the Option S thin-row pattern of 0x0044F65A).
#define FABLE_RETAIL_CSKELETALMORPHDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CSkeletalMorphDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit default constructor (this row's leaf), the class's vftable and its
// scalar deleting destructor (the leaf of 0x004E3DEF).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCSkeletalMorphDef()
{
    delete new CSkeletalMorphDef;   // implicit default constructor (RN-WN3A-3)
}
}
