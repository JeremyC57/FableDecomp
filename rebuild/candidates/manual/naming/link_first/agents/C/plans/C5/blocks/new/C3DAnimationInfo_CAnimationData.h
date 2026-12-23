// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_C3DANIMATIONINFO_CANIMATIONDATA
#ifndef FABLE_ENGINE_C3DANIMATIONINFO_CANIMATIONDATA_H
#define FABLE_ENGINE_C3DANIMATIONINFO_CANIMATIONDATA_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CResource.h"
class C3DAnimationInfo { public:
class CAnimationData : public CResource {
public:
    virtual ~CAnimationData();                                                                                               // slot 0 0x00A2DB10
    virtual bool UnloadResource();                                                                                           // slot 2 0x00A25AE0
    virtual bool IsResourceLoaded() const;                                                                                   // slot 4 0x00A23FC0
    virtual void OnResourceLoaded();                                                                                         // slot 5 0x00A259F0
public:   // members: size only
    unsigned char _body[0x28];
}; };
#endif
#endif
