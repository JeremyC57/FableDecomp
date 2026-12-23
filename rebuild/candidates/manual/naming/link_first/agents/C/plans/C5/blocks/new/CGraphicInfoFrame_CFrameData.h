// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CGRAPHICINFOFRAME_CFRAMEDATA
#ifndef FABLE_ENGINE_CGRAPHICINFOFRAME_CFRAMEDATA_H
#define FABLE_ENGINE_CGRAPHICINFOFRAME_CFRAMEDATA_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_VT_CMANAGEDTEXTUREOWNER
#define FABLE_RETAIL_VT_CMANAGEDTEXTUREOWNER
#endif
#include "engine/CManagedTextureOwner.h"
class CGraphicInfoFrame { public:
class CFrameData : public CManagedTextureOwner {
public:
    virtual ~CFrameData();                                                                                                   // slot 0 0x00A010A0
    virtual unsigned long GetUnloadableMemory() const;                                                                       // slot 3 0x009FD830
    virtual bool IsResourceLoaded() const;                                                                                   // slot 4 0x009FD7F0
    virtual void OnResourceLoaded();                                                                                         // slot 5 0x009FF860
    virtual unsigned long GetDebugMemoryInUse() const;                                                                       // slot 8 0x009FDCB0
    virtual void ResetDebugMemoryInUse();                                                                                    // slot 9 0x009FD4D0
    virtual void ReleaseTexture();                                                                                           // slot 10 0x009FEA00
public:   // members: size only
    unsigned char _body[0x30];
}; };
#endif
#endif
