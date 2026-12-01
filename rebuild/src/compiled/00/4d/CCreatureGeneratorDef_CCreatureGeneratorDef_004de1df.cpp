// CCreatureGeneratorDef::CCreatureGeneratorDef() -- the compiler-generated default constructor of the header class: the out-of-line CSubDefClassBase()
//   0x0044C0C0, this class's vftable 0x01241384, then the members default-constructed
// Leaf: ??0CCreatureGeneratorDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DE1DF, thiscall. Identity: stores vtable 0x01241384, RTTI .?AVCCreatureGeneratorDef@@ :
//   CSubDefClassBase; Ego_r.pdb / FableWin.pdb ??0CCreatureGeneratorDef@@QAE@XZ.
// Port (wfh5 F-WN3A-1; draft wfn3 F-B1-4; unit with the scalar deleting destructor 0x004E0529): the implicit constructor VC7.1 emits for the shared
//   header class (engine/CCreatureGeneratorDef.h under FABLE_RETAIL_CCREATUREGENERATORDEF_VIRTUAL_DECLS). This TU also emits the class's vftable and
//   ??_GCCreatureGeneratorDef@@UAEPAXI@Z, which is the row 0x004E0529 (an include of this file, the Option S thin-row pattern of 0x0044F65A).
#define FABLE_RETAIL_CCREATUREGENERATORDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCreatureGeneratorDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit default constructor (this row's leaf), the class's vftable and its
// scalar deleting destructor (the leaf of 0x004E0529).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCCreatureGeneratorDef()
{
    delete new CCreatureGeneratorDef;   // implicit default constructor (the copy-constructor form of 0x00459AA2 gains a NEQ vector copy constructor, NF559-1)
}
}
