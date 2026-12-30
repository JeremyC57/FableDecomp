// CEnvironmentThemeDaySetDef::Alloc() -- the def factory: new CEnvironmentThemeDaySetDef (operator new 0x00BFEA1A, 0x6C bytes), then a tail jump to the implicit default constructor 0x00455C43 when the block is not null
// Leaf: ?Alloc@CEnvironmentThemeDaySetDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045C0E1, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CEnvironmentThemeDaySetDef@@SIPAVCDefClassBase@@XZ;
//   push 0x6C = sizeof(CEnvironmentThemeDaySetDef) (header assert). Shape: `return new CEnvironmentThemeDaySetDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CEnvironmentThemeDaySetDef::CEnvironmentThemeDaySetDef() 0x00455C43 (??0CEnvironmentThemeDaySetDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
// Constructor: compiler-generated in the type records of Ego_r.pdb and FableWin.pdb, so the class declares none. VC7.1 writes it here (0x00455C43) with the class table and the
//   functions behind it; 0x00455C43 and 0x00455C64 are thin rows of this file. The class is that of engine/CEnvironmentThemeDaySetDef.h.
#ifdef _MSC_VER
#pragma optimize("s", on)   // size unit: the constructor and the destructors that VC7.1 writes here are the size copies of Fable.exe
#endif
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF_IMPLICIT_CTOR
#include "engine/CEnvironmentThemeDaySetDef.h"

CDefClassBase* FABLE_FASTCALL CEnvironmentThemeDaySetDef::Alloc()
{
    return new CEnvironmentThemeDaySetDef;
}
