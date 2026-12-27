// CPlayerInventoryDef::Alloc() -- the def factory: new CPlayerInventoryDef (operator new 0x00BFEA1A, 0x70 bytes), then a tail jump to the out-of-line default constructor 0x00459AF3 when the block is not null
// Leaf: ?Alloc@CPlayerInventoryDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00462F7D, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CPlayerInventoryDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CPlayerInventoryDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CPlayerInventoryDef::CPlayerInventoryDef() 0x00459AF3 (??0CPlayerInventoryDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CPlayerInventoryDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x70`.
// Ctor: user-declared in Ego_r + FableWin (both PDBs' type records), declared here as in retail; the factory calls the landed copy.
// Overrides: both PDBs' CPlayerInventoryDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x00467553 (Ego_r.pdb + FableWin.pdb), Copy 0x00462E28 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00459B53 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
class CPlayerInventoryDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CPlayerInventoryDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::vector<long> Slot;    // Ego_r +0x40
    std::vector<long> MaxInSlot;    // Ego_r +0x50
    std::vector<long> InitialAmount;    // Ego_r +0x60
    std::vector<bool> IsUsable;    // Ego_r +0x70
    long InitialSelectedSlot;    // Ego_r +0x84
};
FABLE_STATIC_ASSERT(sizeof(CPlayerInventoryDef) == 0x70);

CDefClassBase* FABLE_FASTCALL CPlayerInventoryDef::Alloc()
{
    return new CPlayerInventoryDef;
}