#ifndef FABLE_ENGINE_CENGINELOCALDETAILGENERATOR_H
#define FABLE_ENGINE_CENGINELOCALDETAILGENERATOR_H
// New header (chunk 731, 2026-11-03; one model, no class macro: no generated default exists): RTTI .?AVCEngineLocalDetailGenerator@@ (vtable 0x012A2588) : CEngineComponent (+0x0); sizeof 0x7C from
// CEngine::Initialise 0x00B26360 (`new` of 0x7C bytes before the constructor call). Constructor ??0CEngineLocalDetailGenerator@@QAE@_N@Z 0x00B59B60 and
// the PeekSceneFilterFlags override (?PeekSceneFilterFlags@CEngineLocalDetailGenerator@@UBEKXZ): Ego_r.pdb / FableWin.pdb. Own members are
// not modelled yet (one opaque block; the generated Ego_r model below lists their names).
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#include "rebuild_abi.h"
#include "engine/CEngineComponent.h"
class CEngineInit;
#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MEMBERS
#include "engine/CArray.h"
class CLocalDetailObjectCollectionType;
#endif
class CEngineLocalDetailGenerator : public CEngineComponent {
public:
    CEngineLocalDetailGenerator(bool);         // 0x00B59B60 ??0CEngineLocalDetailGenerator@@QAE@_N@Z
#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MEMBERS
    // Opt-in (row 0x00B59B60): the destructor, the overrides of slots 1 and 3 (table 0x012A2588) and the members that its constructor sets, with the names of both PDBs. No layout change.
    virtual ~CEngineLocalDetailGenerator();                                                  // slot 0, 0x00B59BE0
    virtual void FrameStart(const CEngineComponentParams& params);                          // slot 1, 0x00B59A30
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams& params);            // slot 3, 0x00B599C0
#endif
    virtual unsigned long PeekSceneFilterFlags() const;
#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_UPDATELOADINGDISTANCE
    // Opt-in (row 0x00B24690): ?UpdateLoadingDistanceVideoOptions@CEngineLocalDetailGenerator@@QAEXABVCEngineVideoOptionsDef@@@Z (all three
    // PDBs), out of line in retail. Declaration only: no layout change.
    void UpdateLoadingDistanceVideoOptions(const class CEngineVideoOptionsDef& def);        // 0x00B59870
#endif
#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MODIFYFADEDISTANCE
    // Opt-in (kit C_NHEAD_3, row 0x00BDDA80): ?ModifyFadeDistanceForVideoOptions@CEngineLocalDetailGenerator@@QAEMKM@Z (both PDBs). Declaration only.
    float ModifyFadeDistanceForVideoOptions(unsigned long primitive_type_mask, float fade_distance);   // 0x00B597E0
#endif
#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MEMBERS
private:
    struct CRuntimeFadeDistanceModiferTableEntry {
        float DistanceClampMin;
        float DistanceFactor;
    };
    CArray<CLocalDetailObjectCollectionType*> ObjectCollectionTypes;     // +0x0c
#ifdef FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_OLDCAMERAPOS
    C3DVector OldCameraPos;                                              // +0x18 (Ego_r.pdb; FrameStart 0x00B59A30 writes it). Needs engine/C3DVector.h first
#else
    unsigned char _pad_0x18[0xc];                                        // +0x18 (retail has 12 bytes for the 0x40 of Ego_r.pdb; not modelled)
#endif
    bool  ZSpriteGenerationEnabled;                                      // +0x24
    long  StippleAlphaMeshBias;                                          // +0x28
    long  RepeatedMeshBatchSize;                                         // +0x2c
    float LocalDetailMaxUpdateTime;                                      // +0x30
    bool  LocalDetailEnabled;                                            // +0x34
    bool  DynamicUpdateEnabled;                                          // +0x35
    long  MinimumFileBlockSize;                                          // +0x38
    CRuntimeFadeDistanceModiferTableEntry RuntimeFadeDistanceModiferTable[8];   // +0x3c
#elif defined(FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_ZSPRITE_PASS26)
    // Overlay opt-in (row 0x00BAA870): FableWin.pdb inline ?PeekZSpriteGenerationEnabled@CEngineLocalDetailGenerator@@QBE_NXZ; Ego_r.pdb
    // ZSpriteGenerationEnabled at retail +0x24 (0x00BAA944 reads [g_pLocalDetailGenerator]+24h; the landed 0x00B59B60 ctor stores it there).
    bool PeekZSpriteGenerationEnabled() const { return ZSpriteGenerationEnabled; }
private:
    unsigned char _pad_0xc[0x24 - 0xc];
    bool ZSpriteGenerationEnabled;                                       // +0x24
    unsigned char _pad_0x25[0x7c - 0x25];
#else
private:
#ifdef FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
    unsigned char _pad_0xc[0x28 - 0xc];
    long StippleAlphaMeshBias;
    unsigned char _pad_0x2c[0x7c - 0x2c];
public:
    long GetStippleAlphaMeshBias() const { return StippleAlphaMeshBias; }
#else
    unsigned char _pad_0xc[0x70];
#endif               // +0xc members not modelled yet (Ego_r.pdb names; retail STLport sizes)
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CEngineLocalDetailGenerator) == 0x7c);
#endif // FABLE_ENGINE_CENGINELOCALDETAILGENERATOR_H
