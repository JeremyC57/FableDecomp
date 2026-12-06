#ifndef FABLE_ENGINE_CTHINGBUILDINGDEF_RETAIL_ENTRY_H
#define FABLE_ENGINE_CTHINGBUILDINGDEF_RETAIL_ENTRY_H
#ifdef FABLE_RETAIL_CTHINGBUILDINGDEF
// Retail opt-in (agentNF9, the CThingBuilding definition rows 0x0082D2D0..0x0082D8C0): Ego_r.pdb CThingBuildingDef
// (struct_layouts_egor.tsv, 0xA8 bytes; class key V) on the retail CThingBaseDef (0x70, Ego_r 0x74): every member sits 4 bytes
// below its PDB offset. Retail reads SimBuildingDef +0x74 (0x0082D2D0), Graphic +0x78 (0x0082D6F0 `add edi,78h`, 14 bytes),
// WallMaterial +0x88 (0x0082D6B0 / 0x0082D5C0), FloorMaterial +0x8C (0x0082D7D0), the reverb pair +0x90/+0x94 (0x0082D8C0),
// CameraManagerSetIndex +0x9C (0x0082D3B0) and UseHighDetailQuadTree as bit 0 of +0xA0 (0x0082D870 `mov al,[..+0A0h] ; and al,1`).
// Natural alignment (not packed): Ego_r puts WallMaterial 16 bytes after the 14-byte Graphic, retail too.
#include "engine/CThingBaseDef.h"
#include "engine/CEngineGraphic.h"
// Ego_r.pdb enum EReverbEnvironmentType (the type of ReverbEnvironmentType and of GetReverbSettings' first parameter,
// ?GetReverbSettings@CThingBuilding@@QBEXAAW4EReverbEnvironmentType@@AAM@Z). Its enumerators are in no name set on disk, so
// none is declared here (the rows only copy the value).
enum EReverbEnvironmentType { };
class CThingBuildingDef : public CThingBaseDef {
public:
    long DieOffTimer;                                                    // +0x70 (Ego_r +0x74)
    unsigned long SimBuildingDef;                                        // +0x74
    CEngineGraphic Graphic;                                              // +0x78 (14 bytes)
    long WallMaterial;                                                   // +0x88
    long FloorMaterial;                                                  // +0x8C
    EReverbEnvironmentType ReverbEnvironmentType;                        // +0x90
    float ReverbEnvironmentLevel;                                        // +0x94
    float OutsideOcclusionLevel;                                         // +0x98
    long CameraManagerSetIndex;                                          // +0x9C
    bool UseHighDetailQuadTree:1, IsSelfIlluminating:1, IsPartOfHeroGuild:1, HasWeatherMask:1;   // +0xA0
#ifdef FABLE_RETAIL_CTHINGBUILDINGDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CThingBuildingDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTHINGBUILDINGDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x00459308 CThingBuildingDef::Alloc): declarations only, no layout change.
    // ??0CThingBuildingDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00454B5F; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CThingBuildingDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CThingBuildingDef@@UAEXAAVCPersistContext@@@Z 0x00454B8E (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CThingBuildingDef@@UAEXPBVCDefClassBase@@@Z 0x004643CA (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CThingBuildingDef@@UAEKXZ 0x00454B88 (FableWin.pdb name set only: one PDB)
public:
    CThingBuildingDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(29, sizeof(CThingBuildingDef)==0xa4);
#else
#include "engine/_quarantine/CThingBuildingDef.h"
#endif
#endif
