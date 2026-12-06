#ifndef FABLE_ENGINE_CTHINGVILLAGEDEF_H
#define FABLE_ENGINE_CTHINGVILLAGEDEF_H
// CThingVillageDef (new shared header, agentNF9, row 0x0083B520 CThingVillage::GetCurrentGraphic): Ego_r.pdb CThingVillageDef
// (struct_layouts_egor.tsv, 0x84 bytes; class key V; RTTI .?AVCThingVillageDef@@ : CThingBaseDef) on the retail CThingBaseDef (0x70,
// Ego_r 0x74): Graphic +0x70 (Ego_r +0x74; retail copies the 14 bytes from +0x70, 0x0083B5C8).
#include "engine/CThingBaseDef.h"
#include "engine/CEngineGraphic.h"
class CThingVillageDef : public CThingBaseDef {
public:
    CEngineGraphic Graphic;                                              // +0x70
#ifdef FABLE_RETAIL_CTHINGVILLAGEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CThingVillageDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTHINGVILLAGEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004594CD CThingVillageDef::Alloc): declarations only, no layout change.
    // ??0CThingVillageDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00454F32; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CThingVillageDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CThingVillageDef@@UAEXAAVCPersistContext@@@Z 0x00454F5F (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CThingVillageDef@@UAEXPBVCDefClassBase@@@Z 0x00464513 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CThingVillageDef@@UAEKXZ 0x00454F59 (FableWin.pdb name set only: one PDB)
public:
    CThingVillageDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
