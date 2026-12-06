// CSpecialAbilitiesSummonSpellDef::Alloc() -- the def factory: new CSpecialAbilitiesSummonSpellDef (operator new 0x00BFEA1A, 0x6C bytes), then a tail jump to the out-of-line default constructor 0x00457DA9 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesSummonSpellDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004604B4, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSpecialAbilitiesSummonSpellDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CSpecialAbilitiesSummonSpellDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesSummonSpellDef::CSpecialAbilitiesSummonSpellDef() 0x00457DA9 (??0CSpecialAbilitiesSummonSpellDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CSpecialAbilitiesSummonSpellDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x6C`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CSpecialAbilitiesSummonSpellDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x0046A6DD (Ego_r.pdb + FableWin.pdb), Copy 0x00460452 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00457DE3 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
class CSpecialAbilitiesSummonSpellDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSpecialAbilitiesSummonSpellDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::vector<float> TimeOfSummon;    // Ego_r +0x40
    CDefString BaseSummonCreatureName;    // Ego_r +0x50
    float FadeInTime;    // Ego_r +0x54
    float FadeOutTime;    // Ego_r +0x58
    long ResetCreatureManaCost;    // Ego_r +0x5C
    std::vector<long> SummonTintColour;    // Ego_r +0x60
    CCharString EyeLeftDummyPointName;    // Ego_r +0x70
    CCharString EyeRightDummyPointName;    // Ego_r +0x74
};
FABLE_STATIC_ASSERT(sizeof(CSpecialAbilitiesSummonSpellDef) == 0x6C);

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesSummonSpellDef::Alloc()
{
    return new CSpecialAbilitiesSummonSpellDef;
}