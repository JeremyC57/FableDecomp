// CSoundAtmospheresDef::Alloc() -- the def factory: new CSoundAtmospheresDef (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the out-of-line default constructor 0x004E1748 when the block is not null
// Leaf: ?Alloc@CSoundAtmospheresDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E32E3, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSoundAtmospheresDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CSoundAtmospheresDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSoundAtmospheresDef::CSoundAtmospheresDef() 0x004E1748 (??0CSoundAtmospheresDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CSoundAtmospheresDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CSubDefClassBase.h retail model (RTTI and the pool: CSubDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x34`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CSoundAtmospheresDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004EC153 (Ego_r.pdb + FableWin.pdb), Copy 0x004E3FD0 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004E1765 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
class CSoundAtmospheresDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSoundAtmospheresDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::vector<CCharString> SoundAtmospheres;    // Ego_r +0x28
};
FABLE_STATIC_ASSERT(sizeof(CSoundAtmospheresDef) == 0x34);

CDefClassBase* FABLE_FASTCALL CSoundAtmospheresDef::Alloc()
{
    return new CSoundAtmospheresDef;
}