#ifndef FABLE_ENGINE_CVILLAGERINTERACTIONSDEF_H
#define FABLE_ENGINE_CVILLAGERINTERACTIONSDEF_H
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"

// The retail constructor at 00456F09 and Copy at 0045E620 establish the member offsets.
class CVillagerInteractionsDef : public CParentDefClassBase {
public:
    CDefString Animation1;                                  // +0x3C
    CDefString Animation2;                                  // +0x40
    float      Distance;                                    // +0x44
#ifdef FABLE_RETAIL_CVILLAGERINTERACTIONSDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x0045E645 CVillagerInteractionsDef::Alloc): the static allocator ?Alloc@CVillagerInteractionsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CVILLAGERINTERACTIONSDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045E645 CVillagerInteractionsDef::Alloc): declarations only, no layout change.
    // ??0CVillagerInteractionsDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00456F09; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CVillagerInteractionsDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CVillagerInteractionsDef@@UAEXAAVCPersistContext@@@Z 0x00456F27 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CVillagerInteractionsDef@@UAEXPBVCDefClassBase@@@Z 0x0045E620 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CVillagerInteractionsDef@@UAEKXZ 0x00456F23 (Ego_r.pdb + FableWin.pdb)
public:
    CVillagerInteractionsDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
