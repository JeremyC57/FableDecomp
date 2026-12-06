// CIdleSchedulerDef::Alloc() -- the def factory: new CIdleSchedulerDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x004E3F21 when the block is not null
// Leaf: ?Alloc@CIdleSchedulerDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E6232, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CIdleSchedulerDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CIdleSchedulerDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CIdleSchedulerDef::CIdleSchedulerDef() 0x004E3F21 (??0CIdleSchedulerDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CIdleSchedulerDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x48`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CIdleSchedulerDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004E6248 (Ego_r.pdb + FableWin.pdb), Copy 0x004E60EE (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004E3F3B (FableWin.pdb name set only: one PDB).
// Enum EIdleStateGroup: no shared header defines it (engine/CTCIdleScheduler.h, engine/campfire_types.h only forward-declare it); declared here as an MS forward enum, as engine/CDegradableDef.h does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_map.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
#ifdef _MSC_VER
enum EIdleStateGroup;
#else
enum EIdleStateGroup { };
#endif
class CIdleSchedulerDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CIdleSchedulerDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::map<EIdleStateGroup, long> Period;    // Ego_r +0x40
};
FABLE_STATIC_ASSERT(sizeof(CIdleSchedulerDef) == 0x48);

CDefClassBase* FABLE_FASTCALL CIdleSchedulerDef::Alloc()
{
    return new CIdleSchedulerDef;
}