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
    // ??0COpinionReactionMaskDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00456CE1; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' COpinionReactionMaskDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@COpinionReactionMaskDef@@UAEXAAVCPersistContext@@@Z 0x0045DE67 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@COpinionReactionMaskDef@@UAEXPBVCDefClassBase@@@Z 0x0045DD00 (FableWin.pdb name set only: one PDB)
    //   ?GetSizeofClass@COpinionReactionMaskDef@@UAEKXZ 0x00456CFB (FableWin.pdb name set only: one PDB)
public:
    COpinionReactionMaskDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
#endif
