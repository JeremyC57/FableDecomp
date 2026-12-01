// CReplaceableMeshDef::CReplaceableMeshDef() -- the compiler-generated default constructor of the header class: the out-of-line CSubDefClassBase()
//   0x0044C0C0, this class's vftable 0x012430BC, then the members default-constructed
// Leaf: ??0CReplaceableMeshDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E3E4C, thiscall. Identity: stores vtable 0x012430BC, RTTI .?AVCReplaceableMeshDef@@ :
//   CSubDefClassBase; Ego_r.pdb / FableWin.pdb ??0CReplaceableMeshDef@@QAE@XZ.
// Port (wfh5 F-WN3A-1; draft wfn3 F-B1-4; unit with the scalar deleting destructor 0x004E3E6D): the implicit constructor VC7.1 emits for the shared
//   header class (engine/CReplaceableMeshDef.h under FABLE_RETAIL_CREPLACEABLEMESHDEF_VIRTUAL_DECLS). This TU also emits the class's vftable and
//   ??_GCReplaceableMeshDef@@UAEPAXI@Z, which is the row 0x004E3E6D (an include of this file, the Option S thin-row pattern of 0x0044F65A).
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#include "fable_string.h"
#include "engine/CReplaceableMeshDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit default constructor (this row's leaf), the class's vftable and its
// scalar deleting destructor (the leaf of 0x004E3E6D).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCReplaceableMeshDef()
{
    delete new CReplaceableMeshDef;   // implicit default constructor (the copy-constructor form of 0x00459AA2 gains a NEQ vector copy constructor, NF559-1)
}
}
