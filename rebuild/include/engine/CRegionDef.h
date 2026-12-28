#ifndef FABLE_ENGINE_CREGIONDEF_H
#define FABLE_ENGINE_CREGIONDEF_H
// Retail model (chunk 2025, row 0x00605570 CTCInventoryMap::ConstructRegionDescription; new header, no repo copy existed).
// Ego_r.pdb CRegionDef (struct_layouts_egor.tsv, 0xD0, members from +0x40) with retail offsets: the landed CRegionDef::Transfer
// 0x004715AB reads EnvironmentTheme at +0x3C (the retail CParentDefClassBase prefix is 0x39 bytes, Ego_r 0x3D, so the first member
// sits 4 below its PDB offset) and the CSoundMap member is 0x20 bytes (PDB 0x28: STLport maps are 12 bytes in retail), so every later
// member sits 0x0C below its PDB offset; the landed CRegion::GetWorldMapOffset 0x006BBF40 reads WorldMapOffset at +0xAC (PDB 0xB8) and
// ConstructRegionDescription reads RegionDescription (PDB +0xAC, unsigned long, a text-bank id) at +0xA0 (0x006058EB / 0x0060595E).
// Base: CParentDefClassBase (Ego_r: 0x3D rounded to the first member +0x40; retail 0x39 rounded to +0x3C). Members whose types have
// no shared header stay opaque with their real type in a comment. Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include "engine/CParentDefClassBase.h"
#include "engine/C2DVector.h"
#ifdef FABLE_RETAIL_CREGIONDEF_SOUNDMAP
// Opt-in (row 0x004564B5): the members SoundMap and WanderingPopulationScriptDefName with their real types (Ego_r.pdb). Needs
// FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_CSOUNDMAP. Same layout.
#include "engine/CSoundMap.h"
#endif
class CRegionDef : public CParentDefClassBase {
public:
    long          EnvironmentTheme;                          // +0x3c
    long          InternalEnvironmentTheme;                  // +0x40
    long          InternalLightingChannelCount;              // +0x44
    long          CameraManagerSetIndex;                     // +0x48
    long          CameraManagerSetBuildingIndex;             // +0x4c
#ifdef FABLE_RETAIL_CREGIONDEF_SOUNDMAP
    CSoundMap     SoundMap;                                  // +0x50
#else
    unsigned char SoundMap[0x20];                            // +0x50 CSoundMap (retail 0x20)
#endif
    bool          PreventHeroWeaponUse;                      // +0x70
    bool          PreventHeroWillUse;                        // +0x71
#ifdef FABLE_RETAIL_CREGIONDEF_SOUNDMAP
    CDefString    WanderingPopulationScriptDefName;          // +0x74
#else
    unsigned char WanderingPopulationScriptDefName[4];       // +0x74 CDefString
#endif
    long          Music;                                     // +0x78
    unsigned char ReverbEnvironmentType[4];                  // +0x7c EReverbEnvironmentType
    float         ReverbEnvironmentLevel;                    // +0x80
    float         InBuildingOcclusionLevel;                  // +0x84
    bool          UseVillageTime;                            // +0x88
    bool          AllowHenchmen;                             // +0x89
    long          AttachToCameraFX;                          // +0x8c
    bool          EnableSpotlightShadowMode;                 // +0x90
    bool          CheckAllThingsOnMapForCombatCollision;     // +0x91
    long          HeroBreathParticle;                        // +0x94
    long          MaxNumAttackersOnHero;                     // +0x98
    bool          WeaponOutCrime;                            // +0x9c
    bool          UseCrimes;                                 // +0x9d
    bool          DisplayCrimes;                             // +0x9e
    bool          PermitCrimes;                              // +0x9f
    unsigned long RegionDescription;                         // +0xa0
    bool          HasSea;                                    // +0xa4
    long          LockToFrameRate;                           // +0xa8
    C2DVector     WorldMapOffset;                            // +0xac
    C2DVector     NameGraphicOffset;                         // +0xb4
    unsigned char NameGraphic[4];                            // +0xbc EWorldMapNameGraphic
    float         FishWeightMult;                            // +0xc0
#ifdef FABLE_RETAIL_CREGIONDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CRegionDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CREGIONDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045D2B8 CRegionDef::Alloc): declarations only, no layout change.
    // ??0CRegionDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004564B5; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CRegionDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CRegionDef@@UAEXAAVCPersistContext@@@Z 0x004715AB (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CRegionDef@@UAEXPBVCDefClassBase@@@Z 0x0045CE43 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CRegionDef@@UAEKXZ 0x004564E5 (FableWin.pdb name set only: one PDB)
public:
    CRegionDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(47, offsetof(CRegionDef, EnvironmentTheme) == 0x3c);
FABLE_STATIC_ASSERT_AT(48, offsetof(CRegionDef, PreventHeroWeaponUse) == 0x70);
FABLE_STATIC_ASSERT_AT(49, offsetof(CRegionDef, RegionDescription) == 0xa0);
FABLE_STATIC_ASSERT_AT(50, offsetof(CRegionDef, WorldMapOffset) == 0xac);
FABLE_STATIC_ASSERT_AT(51, sizeof(CRegionDef) == 0xc4);
#endif // FABLE_ENGINE_CREGIONDEF_H
