#ifndef FABLE_ENGINE_CMESHBANKSTATEBLOCK_H
#define FABLE_ENGINE_CMESHBANKSTATEBLOCK_H
#ifdef FABLE_RETAIL_CMESHBANKSTATEBLOCK
#include "engine/CBankStateBlock.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

class C3DBoundingBox;

// Both donor type records contain the base, four scalar controls and these nested types.
// Retail uses two 12-byte STLport trees and allocates 0x34 bytes in SetupEditorAnimation.
// The 006FD040 and 00A2D710 destructor TUs omit their own vptr write before member teardown.
#if defined(FABLE_RETAIL_STLP_NAMES_DTOR) && defined(_MSC_VER)
class __declspec(novtable) CMeshBankStateBlock : public CBankStateBlock {
#else
class CMeshBankStateBlock : public CBankStateBlock {
#endif
public:
    struct CStateBlock {
        bool EnableLOD, PreserveMaterials, GenericAnimation, UnpackedPositions;
        long MaxLODs, ResourcePhysicsMeshIndex, AnimationVersion;
    };
    class CLODStateBlock {
    public:
        typedef std::map<CCharString, long> TBoneLODSet;
#ifdef FABLE_RETAIL_CMESHBANKSTATEBLOCK_BONE_LODS
        // Ego_r 00B63970, FableWin 0312F910.
        void GetBoneLODs(std::set<CCharString>& bones, long lod);
#endif
#ifdef FABLE_RETAIL_STLP_NAMES_DTOR
        ~CLODStateBlock();
#endif
#ifdef FABLE_RETAIL_CMESHBANKSTATEBLOCK_CLODSTATEBLOCK_ASSIGN_ONE
        CLODStateBlock& operator=(const CLODStateBlock& other);              // opt-in (row 0x00A2D6C0): out of line in retail, 0x00A2CF50. Declaration only.
#endif
        TBoneLODSet BoneLODs;
        CCountedPointer<C3DBoundingBox> MinXYZRange;
    };
    class CAnimationStateBlock {
    public:
        typedef std::set<CCharString> TBoneSet;
        TBoneSet ExcludedBones;
    };
    CMeshBankStateBlock();                                                   // 0x00A2D650
    virtual ~CMeshBankStateBlock();                                           // 0x00A2D710
    virtual void GetDefault(CBankStateBlock&);
    virtual unsigned long CreateCRC();
    CStateBlock State;
    CLODStateBlock LODState;
    CAnimationStateBlock AnimationState;
protected:
    virtual void Set(const CBankStateBlock*);
};
FABLE_STATIC_ASSERT_AT(42, sizeof(CMeshBankStateBlock) == 0x34);
#endif
#endif
