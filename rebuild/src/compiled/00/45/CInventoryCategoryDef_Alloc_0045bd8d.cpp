// CInventoryCategoryDef::Alloc() -- the def factory: new CInventoryCategoryDef (operator new 0x00BFEA1A, 0x58 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CInventoryCategoryDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045BD8D, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CInventoryCategoryDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123346C
//   (RTTI .?AVCInventoryCategoryDef@@ : CParentDefClassBase); push 0x58 = sizeof(CInventoryCategoryDef) (row assert).
// Shape: `return new CInventoryCategoryDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CInventoryCategoryDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CInventoryCategoryDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CInventoryCategoryDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CInventoryCategoryDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) in Ego_r order; retail offsets = Ego_r - 4 (Ego_r's parent 0x3D, retail's 0x39);
//   `// Ego_r +0x..` comments give the Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CInventoryCategoryDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x00455588 (Ego_r.pdb + FableWin.pdb), Copy 0x0045BD3D (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00455584 (FableWin.pdb name set only: one PDB).
// Enum EInventoryCategoryIdentifier: defined only inside engine/CTCInventoryTrade.h / engine/NInventory_CTCInventoryBase.h behind their
//   class opt-ins; declared here as an MS forward enum, as engine/CDegradableDef.h does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
#ifdef _MSC_VER
enum EInventoryCategoryIdentifier;
#else
enum EInventoryCategoryIdentifier { };
#endif
class CInventoryCategoryDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    long Inventory;    // Ego_r +0x40
    long NumberOfSlots;    // Ego_r +0x44
    bool DrawItemSlots;    // Ego_r +0x48
    bool SelectEmptySlots;    // Ego_r +0x49
    bool WrapHighlightCursor;    // Ego_r +0x4A
    unsigned long CategoryName;    // Ego_r +0x4C
    bool AllowItemsToFillMoreThanOneSlot;    // Ego_r +0x50
    EInventoryCategoryIdentifier CategoryIdentifier;    // Ego_r +0x54
    bool AddCategoryOnCreate;    // Ego_r +0x58
};
FABLE_STATIC_ASSERT(sizeof(CInventoryCategoryDef) == 0x58);

CDefClassBase* FABLE_FASTCALL CInventoryCategoryDef::Alloc()
{
    return new CInventoryCategoryDef;
}