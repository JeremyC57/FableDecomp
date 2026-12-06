// CSpecialAbilitiesMultiArrowDef::Alloc() -- the def factory: new CSpecialAbilitiesMultiArrowDef (operator new 0x00BFEA1A, 0x80 bytes), then a tail jump to the out-of-line default constructor 0x0045725B when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesMultiArrowDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045F836, 25 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSpecialAbilitiesMultiArrowDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CSpecialAbilitiesMultiArrowDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesMultiArrowDef::CSpecialAbilitiesMultiArrowDef() 0x0045725B (??0CSpecialAbilitiesMultiArrowDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CSpecialAbilitiesMultiArrowDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x80`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CSpecialAbilitiesMultiArrowDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x0046A260 (Ego_r.pdb + FableWin.pdb), Copy 0x0045F7C2 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00457285 (Ego_r.pdb + FableWin.pdb).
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
class CSpecialAbilitiesMultiArrowDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSpecialAbilitiesMultiArrowDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    long NumberOfShots[4];    // Ego_r +0x40
    long NumberInVolley[4];    // Ego_r +0x50
    float AmmoEffectCreationDelaySecs;    // Ego_r +0x60
    CDefString CastSound;    // Ego_r +0x64
    float BowHighlightWidth;    // Ego_r +0x68
    std::vector<long> BowHighlightColor;    // Ego_r +0x6C
    std::vector<float> MultiArrowPerArrowDamageMultiplier;    // Ego_r +0x7C
};
FABLE_STATIC_ASSERT(sizeof(CSpecialAbilitiesMultiArrowDef) == 0x80);

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesMultiArrowDef::Alloc()
{
    return new CSpecialAbilitiesMultiArrowDef;
}