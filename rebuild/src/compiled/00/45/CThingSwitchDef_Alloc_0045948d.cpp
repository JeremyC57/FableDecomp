// CThingSwitchDef::Alloc() -- the def factory: new CThingSwitchDef (operator new 0x00BFEA1A, 0x74 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CThingSwitchDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045948D, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CThingSwitchDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x012332CC
//   (RTTI .?AVCThingSwitchDef@@ : CParentDefClassBase); push 0x74 = sizeof(CThingSwitchDef) (row assert).
// Shape: `return new CThingSwitchDef;` -- the new-expression's null test, then the inlined implicit ctor: CThingBaseDef::CThingBaseDef() 0x006772D0
//   (??0CThingBaseDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CThingSwitchDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CThingSwitchDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CThingSwitchDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CThingSwitchDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CThingBaseDef.h retail model (RTTI and the pool: CThingBaseDef), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) in Ego_r order; retail offsets = Ego_r - 4 (Ego_r's parent 0x3D, retail's 0x39);
//   `// Ego_r +0x..` comments give the Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CThingSwitchDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x00454F15 (Ego_r.pdb + FableWin.pdb), Copy 0x004644FA (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00454F11 (Ego_r.pdb + FableWin.pdb).
// Base: engine/CThingBaseDef.h retail branch with its user-declared ctor (both PDBs: user-declared; 0x006772D0, which retail's
//   inlined implicit CThingSwitchDef ctor calls) and Components typed (_COMPONENTS, NF355), so the emitted compiler-generated
//   ~CThingBaseDef COMDAT equals retail's 0x00454B4C (without it the copy is a 5-byte jmp and reads NEQ).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL
#define FABLE_RETAIL_CTHINGBASEDEF_COMPONENTS
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingMarkerDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
class CThingSwitchDef : public CThingBaseDef {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    ESwitchTriggerType TriggerType;    // Ego_r +0x74
};
FABLE_STATIC_ASSERT(sizeof(CThingSwitchDef) == 0x74);

CDefClassBase* FABLE_FASTCALL CThingSwitchDef::Alloc()
{
    return new CThingSwitchDef;
}