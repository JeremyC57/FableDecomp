// CClockDef::Alloc() -- the def factory: new CClockDef (operator new 0x00BFEA1A, 0x38 bytes), then a tail jump to the out-of-line default constructor 0x004E380E when the block is not null
// Leaf: ?Alloc@CClockDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E4477, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CClockDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CClockDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CClockDef::CClockDef() 0x004E380E (??0CClockDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CClockDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CSubDefClassBase.h retail model (RTTI and the pool: CSubDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x38`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CClockDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004E448D (Ego_r.pdb + FableWin.pdb), Copy 0x004E444B (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004E3828 (Ego_r.pdb + FableWin.pdb).
// Enum EClockHandType: no shared header defines it; declared here as an MS forward enum, as engine/CDegradableDef.h does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_map.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
#ifdef _MSC_VER
enum EClockHandType;
#else
enum EClockHandType { };
#endif
class CClockDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CClockDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::map<CCharString, long> Sound;    // Ego_r +0x28
    EClockHandType HandType;    // Ego_r +0x38
};
FABLE_STATIC_ASSERT(sizeof(CClockDef) == 0x38);

CDefClassBase* FABLE_FASTCALL CClockDef::Alloc()
{
    return new CClockDef;
}