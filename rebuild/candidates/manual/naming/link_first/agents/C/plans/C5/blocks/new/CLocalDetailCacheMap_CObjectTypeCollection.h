// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CLOCALDETAILCACHEMAP_COBJECTTYPECOLLECTION
#ifndef FABLE_ENGINE_CLOCALDETAILCACHEMAP_COBJECTTYPECOLLECTION_H
#define FABLE_ENGINE_CLOCALDETAILCACHEMAP_COBJECTTYPECOLLECTION_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCE
#endif
#include "engine/CMovableResource.h"
class CLocalDetailCacheMap { public:
class CObjectTypeCollection : public CMovableResource {
public:
    virtual ~CObjectTypeCollection();                                                                                        // slot 0 0x00BDF9B0
    virtual void RelocateData(long, void*, void*, long);                                                                     // slot 1 0x00BDDDE0
    virtual bool CanRelocateData(long) const;                                                                                // slot 2 0x00BDD910
public:   // members: PDB layout (debug sizes; check container members against retail)
    unsigned char            Type[0x4];        // +0x04 CLocalDetailObjectCollectionType *
    unsigned char            Primitives[0x4];        // +0x08 CLocalDetailPrimitiveBase *
    unsigned char            Next[0x4];        // +0x0c CObjectTypeCollection *
    unsigned char            Map[0x4];        // +0x10 CLocalDetailCacheMap *
    unsigned char            SourceObjects[0x4];        // +0x14 CSourceObject *
    bool                     RenderUpdateNeeded;        // +0x18
}; };
#endif
#endif
