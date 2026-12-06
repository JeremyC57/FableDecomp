#ifndef FABLE_ENGINE_FACTION_DEFINITION_PASS30_H
#define FABLE_ENGINE_FACTION_DEFINITION_PASS30_H
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
// Retail RTTI at 01233B14 derives from CParentDefClassBase. Both original PDBs identify the two vectors.
class CFactionDef : public CParentDefClassBase {
public:
    std::vector<CCharString> EnemyFactions;
    std::vector<CCharString> AlliedFactions;
#ifdef FABLE_RETAIL_CFACTIONDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x0045D329 CFactionDef::Alloc): the static allocator ?Alloc@CFactionDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CFACTIONDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045D329 CFactionDef::Alloc): declarations only, no layout change.
    // ??0CFactionDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004564EB; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CFactionDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CFactionDef@@UAEXAAVCPersistContext@@@Z 0x004717A1 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CFactionDef@@UAEXPBVCDefClassBase@@@Z 0x0045D2F7 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CFactionDef@@UAEKXZ 0x00456511 (FableWin.pdb name set only: one PDB)
public:
    CFactionDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
