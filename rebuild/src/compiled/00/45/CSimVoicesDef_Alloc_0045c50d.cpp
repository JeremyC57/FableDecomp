// CSimVoicesDef::Alloc() -- the def factory: new CSimVoicesDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the out-of-line default constructor 0x00455E72 when the block is not null
// Leaf: ?Alloc@CSimVoicesDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045C50D, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSimVoicesDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CSimVoicesDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSimVoicesDef::CSimVoicesDef() 0x00455E72 (??0CSimVoicesDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CSimVoicesDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x54`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CSimVoicesDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x00464B8A (Ego_r.pdb + FableWin.pdb), Copy 0x0046311F (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00455E8C (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CSimVoice.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
class CSimVoicesDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSimVoicesDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    CSimVoice Entry;    // Ego_r +0x40
};
FABLE_STATIC_ASSERT(sizeof(CSimVoicesDef) == 0x54);

CDefClassBase* FABLE_FASTCALL CSimVoicesDef::Alloc()
{
    return new CSimVoicesDef;
}