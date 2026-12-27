#ifndef FABLE_OPINION_REACTION_MASK_DEF_H
#define FABLE_OPINION_REACTION_MASK_DEF_H
#ifdef FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
class COpinionReactionMaskDef : public CParentDefClassBase {
public:
    bool ReactionEnabledDefault;
    std::map<EOpinionReactionType,bool> ReactionEnabled;
#ifdef FABLE_RETAIL_COPINIONREACTIONMASKDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x0045DE51 COpinionReactionMaskDef::Alloc): the static allocator ?Alloc@COpinionReactionMaskDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_COPINIONREACTIONMASKDEF_DEF_OVERRIDES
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
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
#endif
