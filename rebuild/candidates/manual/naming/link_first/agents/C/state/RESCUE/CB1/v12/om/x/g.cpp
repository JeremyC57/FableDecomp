// COpinionReactionMaskDef::Alloc() -- the factory of the definition: new COpinionReactionMaskDef, 0x48 bytes
// Leaf: ?Alloc@COpinionReactionMaskDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045DE51, 22 bytes, compiled for size, plain `ret`; CGameDefinitionManager::InitAndCompile takes its address at 0x0044D7D0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: operator new 0x00BFEA1A; the constructor that the compiler makes, 0x00456CE1, by the `jmp` at 0x0045DE5F.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_ALLOC
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)   // the compiler's own members of the class take the setting that holds here
class COpinionReactionMaskDef : public CParentDefClassBase {
public:
    bool ReactionEnabledDefault;
    std::map<EOpinionReactionType,bool> ReactionEnabled;
// Opt-in (agent DEF, 2026-12-06, row 0x0045DE51 COpinionReactionMaskDef::Alloc): the static allocator ?Alloc@COpinionReactionMaskDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc() { return new COpinionReactionMaskDef; }
    // Opt-in (agent DEF, 2026-12-06, row 0x0045DE51 COpinionReactionMaskDef::Alloc): declarations only, no layout change.
    // The default constructor 0x00456CE1, the copy constructor, the destructor and operator= 0x0045DD05 are the compiler's own: the class records of
    // Ego_r.pdb and FableWin.pdb mark them so, and the line table of FableWin.pdb has no line for them. So the class does not declare them.
    // CDefClassBase pure-virtual overrides that both PDBs' COpinionReactionMaskDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@COpinionReactionMaskDef@@UAEXAAVCPersistContext@@@Z 0x0045DE67 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@COpinionReactionMaskDef@@UAEXPBVCDefClassBase@@@Z 0x0045DD00 (FableWin.pdb name set only: one PDB)
    //   ?GetSizeofClass@COpinionReactionMaskDef@@UAEKXZ 0x00456CFB (FableWin.pdb name set only: one PDB)
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase* o) { *this = *(const COpinionReactionMaskDef*)o; }
    virtual unsigned long GetSizeofClass() { return sizeof(*this); }
};

typedef CDefClassBase* (FABLE_FASTCALL *F)(); void use(F); void g() { use(COpinionReactionMaskDef::Alloc); }
