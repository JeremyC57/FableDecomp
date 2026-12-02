// CTavernGameShoveHaPennyDef::CTavernGameShoveHaPennyDef() -- the compiler-generated default constructor of the header class: the
//   out-of-line CTavernGameDef() 0x004E1049, this class's vftable 0x01242524, then Regions default-constructed
// Leaf: ??0CTavernGameShoveHaPennyDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E1105, thiscall. Identity: stores vtable 0x01242524, RTTI
//   .?AVCTavernGameShoveHaPennyDef@@ : CTavernGameDef; Ego_r.pdb / FableWin.pdb ??0CTavernGameShoveHaPennyDef@@QAE@XZ.
// Port (wfn3 F-B1-3; header opt-in wfh5 F-WN3A-2; unit with the scalar deleting destructor 0x004E2D89 and ~CTavernGameDef 0x004E108C):
//   the implicit constructor VC7.1 emits for the shared header
//   class (engine/CTavernGameShoveHaPennyDef.h under FABLE_RETAIL_CTAVERNGAMESHOVEHAPENNYDEF_VIRTUAL_DECLS). This TU also emits the
//   class's vftable and ??_GCTavernGameShoveHaPennyDef@@UAEPAXI@Z, which is the row 0x004E2D89 (an include of this file).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CTAVERNGAMESHOVEHAPENNYDEF_RTTI_DECLS
#define FABLE_RETAIL_CTAVERNGAMESHOVEHAPENNYDEF_VIRTUAL_DECLS
#include "fable_string.h"
#include "engine/CTavernGameShoveHaPennyDef.h"
#pragma optimize("s", on)
// (size-optimised def TU; the pragma follows the includes, F519-3)
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit default constructor (this row's leaf), the class's vftable and its
// scalar deleting destructor (the leaf of 0x004E2D89). Internal to this TU (anonymous namespace); never called.
void EmitCTavernGameShoveHaPennyDef()
{
    delete new CTavernGameShoveHaPennyDef;
}
}
