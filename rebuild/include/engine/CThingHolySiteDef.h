#ifndef FABLE_ENGINE_CTHINGHOLYSITEDEF_H
#define FABLE_ENGINE_CTHINGHOLYSITEDEF_H
// CThingHolySiteDef (new shared header, agentNF9, rows 0x0083BAB0 / 0x0083BB40 / 0x0083BBA0): Ego_r.pdb CThingHolySiteDef
// (struct_layouts_egor.tsv, 0x84 bytes; class key V; RTTI .?AVCThingHolySiteDef@@ : CThingBaseDef) on the retail CThingBaseDef (0x70,
// Ego_r 0x74): Graphic +0x70 (Ego_r +0x74, the 14-byte byte-packed CEngineGraphic) and PlayerStart +0x7E (Ego_r +0x82); retail reads the
// byte at +0x7E (0x0083BB8A / 0x0083BBDB `mov al,[eax+7Eh]`). Members only (no PDB member function is called by a landed row).
#include "engine/CThingBaseDef.h"
#include "engine/CEngineGraphic.h"
class CThingHolySiteDef : public CThingBaseDef {
public:
    CEngineGraphic Graphic;                                              // +0x70
    bool PlayerStart;                                                    // +0x7E
#ifdef FABLE_RETAIL_CTHINGHOLYSITEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CThingHolySiteDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITEDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00454DC5: ?GetSizeofClass@CThingHolySiteDef@@UAEKXZ (Ego_r.pdb + FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x00459423 CThingHolySiteDef::Alloc): declarations only, no layout change.
    // ??0CThingHolySiteDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00454D9E; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CThingHolySiteDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CThingHolySiteDef@@UAEXAAVCPersistContext@@@Z 0x00454DCB (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CThingHolySiteDef@@UAEXPBVCDefClassBase@@@Z 0x00464498 (Ego_r.pdb + FableWin.pdb)
public:
    CThingHolySiteDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
#ifdef FABLE_RETAIL_CTHINGBASEDEF
FABLE_STATIC_ASSERT_AT(15, sizeof(CThingHolySiteDef)==0x80);                // the typed (4-aligned) retail CThingBaseDef; the opaque one is 1-aligned
#endif
#endif
