// CRumbleDef::Alloc() -- the def factory: new CRumbleDef (operator new 0x00BFEA1A, 0x40 bytes), then a tail jump to the out-of-line default constructor 0x004E1722 when the block is not null
// Leaf: ?Alloc@CRumbleDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E3290, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CRumbleDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CRumbleDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CRumbleDef::CRumbleDef() 0x004E1722 (??0CRumbleDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CRumbleDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CSubDefClassBase.h retail model (RTTI and the pool: CSubDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x40`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CRumbleDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004E676A (Ego_r.pdb + FableWin.pdb), Copy 0x004E64EE (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004E1744 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
class CRumbleDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CRumbleDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::map<EQuakeStrength, float> QuakeIntensities;    // Ego_r +0x28
    std::map<EQuakeLength, float> QuakeDurations;    // Ego_r +0x38
};
FABLE_STATIC_ASSERT(sizeof(CRumbleDef) == 0x40);

CDefClassBase* FABLE_FASTCALL CRumbleDef::Alloc()
{
    return new CRumbleDef;
}