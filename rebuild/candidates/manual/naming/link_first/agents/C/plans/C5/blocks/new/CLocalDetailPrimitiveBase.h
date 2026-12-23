// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CLOCALDETAILPRIMITIVEBASE
#ifndef FABLE_ENGINE_CLOCALDETAILPRIMITIVEBASE_H
#define FABLE_ENGINE_CLOCALDETAILPRIMITIVEBASE_H
#include "rebuild_abi.h"
class CDataInputStream;
class CDataOutputStream;
class CEngineCamera;
class CLocalDetailObjectCollectionType;
enum LOCAL_DETAIL_PRIMITIVE_TYPE;
struct CLocalDetailMemoryStats;
namespace NLocalDetailCache { class CSourceObject; }
#ifndef FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCE
#endif
#include "engine/CMovableResource.h"
class CLocalDetailPrimitiveBase : public CMovableResource {
public:
    virtual ~CLocalDetailPrimitiveBase();                                                                                    // slot 0 0x00BDF720
    virtual void RelocateData(long, void*, void*, long);                                                                     // slot 1 0x00BDF700
    virtual bool CanRelocateData(long) const;                                                                                // slot 2 0x00BF9A80
    virtual void RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float);    // slot 4 0x00BDF6D0
    virtual void AddObjectsToPrimitiveRenderer() = 0;                                                                        // slot 5 0x00BFEA08
    virtual bool NeedsRenderUpdate();                                                                                        // slot 6 0x00BDF6E0
    virtual void OnPostRelocation();                                                                                         // slot 7 0x00BDF6F0
    virtual bool Load(CDataInputStream&) = 0;                                                                                // slot 8 0x00BFEA08
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const = 0;                                                                 // slot 9 0x00BFEA08
public:   // members: PDB layout (debug sizes; check container members against retail)
    unsigned char            Next[0x4];        // +0x04 CLocalDetailPrimitiveBase *
    unsigned char            BoundingBox[0x18];        // +0x08 C3DBoundingBox
    unsigned char            BoundingSphere[0x10];        // +0x20 C3DBoundingSphere
    unsigned char            Type[0x4];        // +0x30 CLocalDetailObjectCollectionType *
    unsigned char            Map[0x4];        // +0x34 CLocalDetailCacheMap *
};
#endif
#endif
