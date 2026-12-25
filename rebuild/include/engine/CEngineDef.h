#ifndef FABLE_ENGINE_CENGINEDEF_H
#define FABLE_ENGINE_CENGINEDEF_H
// New header (chunk 731, 2026-11-03; one model, no class macro): the def class CEngineDef : CDefClassBase (Ego_r.pdb / FableWin.pdb
// ??0/??_E/Alloc/Copy/GetSizeofClass spellings). sizeof 0x80: retail ?GetSizeofClass@CEngineDef@@UAEKXZ 0x00433FD0 returns it
// (`mov eax,0x80 ; ret`); scalar deleting destructor 0x004340B0 (vtable store in the scalar deleting dtor), Copy 0x00434360. CEngine::Initialise 0x00B26360 holds it through
// CDefPointer<const CEngineDef> and publishes the raw pointer. Own members are not modelled yet (one opaque block after the packed
// 0x25-byte CDefClassBase; the quarantined generated model engine/_quarantine/CEngineDef.h lists the Ego_r names).
#include "rebuild_abi.h"
#include "engine/CDefClassBase.h"
#ifdef FABLE_RETAIL_CENGINEDEF_CLASS
// Opt-in (rows 0x004343F0 and 0x00433F90; needs FABLE_RETAIL_DEF_CLASS_BASE): the class on its base CParentDefClassBase (RTTI of Fable.exe, class table 0x0123118C;
// Alloc 0x004343F0 expands the constructor of that base), with the members of Ego_r.pdb (offsets there + 4) and the functions of the PDB class record.
#include "engine/CParentDefClassBase.h"
class CPersistContext;
class CEngineDef : public CParentDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x00433FE0
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x00434360
    virtual unsigned long GetSizeofClass();                   // slot 20 0x00433FD0
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x004343F0
    float LODErrorTolerance;                                  // +0x3c
    float CharacterLODErrorTolerance;                         // +0x40
    float LODErrorFactor;                                     // +0x44
    float SeaHeight;                                          // +0x48
    float GamePrimitiveDefaultFadeStart;                      // +0x4c
    float GamePrimitiveDefaultFadeRangeRatio;                 // +0x50
    float LocalDetailDefaultFadeStart;                        // +0x54
    float LocalDetailDefaultFadeRangeRatio;                   // +0x58
    float FOV_2D;                                             // +0x5c
    long  LocalDetailBooleanAlphaDefaultAlphaRef;             // +0x60
    long  DefaultPrimitiveAlphaRef;                           // +0x64
    long  TestStaticMesh;                                     // +0x68
    long  TestAnimatedMesh;                                   // +0x6c
    long  TestAnim;                                           // +0x70
    long  TestGraphic;                                        // +0x74
    long  InvalidTextureStandin;                              // +0x78
    long  InvalidThemeStandin;                                // +0x7c
};
FABLE_STATIC_ASSERT(sizeof(CEngineDef) == 0x80);
#else
class CEngineDef : public CDefClassBase {
#if defined(FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28)
    // Ego_r names SeaHeight at +0x48, confirmed by the 0x00BE6880 sea plane load.
private:
    unsigned char _pad_0x25[0x48 - 0x25];
public:
    float SeaHeight;
private:
    unsigned char _pad_0x4c[0x80 - 0x4c];
#elif defined(FABLE_RETAIL_CENGINEDEF_LODERRORTOLERANCE) && !defined(FABLE_RETAIL_CENGINEDEF_FOV_2D)
    // Opt-in (wfE7, row 0x00B33B50): Ego_r.pdb CEngineDef::LODErrorTolerance / CharacterLODErrorTolerance (+0x40 / +0x44 there, retail
    // +0x3C / +0x40: the -4 container shift as FOV_2D), read by the CEnginePrimitiveRenderer ctor (0x00B35CF2 / 0x00B35D02).
private:
    unsigned char _pad_0x25[0x3c - 0x25];
public:
    float LODErrorTolerance;                                             // +0x3c
    float CharacterLODErrorTolerance;                                    // +0x40
private:
    unsigned char _pad_0x44[0x80 - 0x44];
#elif defined(FABLE_RETAIL_CENGINEDEF_FOV_2D)
    // Opt-in (wf21, row 0x00B4AC10): Ego_r.pdb CEngineDef::FOV_2D (+0x60 there, retail +0x5c: the -4 container shift), read by the 2D renderer ctor.
private:
    unsigned char _pad_0x25[0x37];                                       // +0x25 members not modelled yet
public:
    float FOV_2D;                                                        // +0x5c
private:
    unsigned char _pad_0x60[0x20];                                       // +0x60 members not modelled yet
#elif defined(FABLE_RETAIL_CENGINEDEF_DRAW_DISTANCE_PASS27)
private:
    unsigned char _pad_0x25[0x50 - 0x25];
public:
    float GamePrimitiveDefaultFadeRangeRatio;                            // +0x50, Ego_r offset 0x54
private:
    unsigned char _pad_0x54[0x80 - 0x54];
#else
private:
    unsigned char _pad_0x25[0x5b];                                       // +0x25 members not modelled yet
#endif
#ifdef FABLE_RETAIL_CENGINEDEF_GETSIZEOFCLASS
// Opt-in (PLAN5 agent A, E3, row 0x00433FD0): the override of CDefClassBase's slot 20, FableWin.pdb
// ?GetSizeofClass@CEngineDef@@UAEKXZ (retail RTTI vftable of CEngineDef; returns sizeof 0x80). Declaration only; no layout change, no new slot.
public: virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CENGINEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CEngineDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(24, sizeof(CEngineDef) == 0x80);
#endif // FABLE_RETAIL_CENGINEDEF_CLASS
#endif // FABLE_ENGINE_CENGINEDEF_H
