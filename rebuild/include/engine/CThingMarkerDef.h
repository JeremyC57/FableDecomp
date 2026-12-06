#ifndef FABLE_ENGINE_CTHINGMARKERDEF_H
#define FABLE_ENGINE_CTHINGMARKERDEF_H
// CThingMarkerDef (new shared header, agentNF9, rows 0x0083D190 / 0x0083D280): Ego_r.pdb CThingMarkerDef (struct_layouts_egor.tsv,
// 0x8C bytes; class key V; RTTI .?AVCThingMarkerDef@@ : CThingBaseDef) on the retail CThingBaseDef (0x70, Ego_r 0x74): Graphic +0x70,
// TriggerType +0x80, Properties +0x84 (Ego_r +0x74 / +0x84 / +0x88; retail GetProperties reads +0x84, 0x0083D2C5). The enum's
// enumerators are in no name set on disk.
#include "engine/CThingBaseDef.h"
#include "engine/CEngineGraphic.h"
enum ESwitchTriggerType { };                                             // Ego_r.pdb enum (4 bytes); enumerators unproven
class CThingMarkerDef : public CThingBaseDef {
public:
    CEngineGraphic Graphic;                                              // +0x70
    ESwitchTriggerType TriggerType;                                      // +0x80
    unsigned long Properties;                                            // +0x84
#ifdef FABLE_RETAIL_CTHINGMARKERDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CThingMarkerDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTHINGMARKERDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x00459458 CThingMarkerDef::Alloc): declarations only, no layout change.
    // ??0CThingMarkerDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00454DF4; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CThingMarkerDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CThingMarkerDef@@UAEXAAVCPersistContext@@@Z 0x00454E21 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CThingMarkerDef@@UAEXPBVCDefClassBase@@@Z 0x004644C0 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CThingMarkerDef@@UAEKXZ 0x00454E1B (FableWin.pdb name set only: one PDB)
public:
    CThingMarkerDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#ifdef FABLE_RETAIL_CTHINGBASEDEF
FABLE_STATIC_ASSERT_AT(17, sizeof(CThingMarkerDef)==0x88);
#endif
#endif
