#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
extern "C" void __cdecl free(void* block);           // 0x00BFEA14

class CRGBColour {
public:
    unsigned char B, G, R, A;
};
class CCompositeBlendDesc {                         // 16 bytes
public:
    unsigned long TextureIndex;                     // +0x00
    long          BlendType;                        // +0x04 ECompositeBlendType
    CRGBColour    DiffuseColour;                    // +0x08
    CRGBColour    SpecularColour;                   // +0x0C
};
class CCompositeBlendDescVector {                   // vector<CCompositeBlendDesc> (retail STLport, 12 bytes)
public:
    CCompositeBlendDesc* _M_start;
    CCompositeBlendDesc* _M_finish;
    CCompositeBlendDesc* _M_end_of_storage;
    CCompositeBlendDescVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    CCompositeBlendDescVector(const CCompositeBlendDescVector& __x);   // 0x005BB346
    ~CCompositeBlendDescVector()
    {
        if (_M_start != 0)
            free(_M_start);
    }
    CCompositeBlendDescVector& operator=(const CCompositeBlendDescVector& __x);
    void push_back(const CCompositeBlendDesc& __x);                    // 0x006CB010
};
class CEngineTextureDecal {                         // Ego_r.pdb; 20 bytes retail
public:
    long OriginalTextureIndex;                      // +0x00
    long DecalID;                                   // +0x04
    CCompositeBlendDescVector OverlaidBlends;       // +0x08
    CEngineTextureDecal(long texture) : OriginalTextureIndex(texture), DecalID(0) {}
};



class CTCTextureDecal {
public:
    class CEntry {                                  // 24 bytes
    public:
        long EntryID;                               // +0x00
        long TextureID;                             // +0x04
        CCompositeBlendDesc DecalDesc;              // +0x08
    };
    virtual void v00();
    void* ParentThing;                              // +0x04 (CTCBase)
    unsigned char _pad08[0x0c - 0x08];
    std::list<CEntry> Decals;                       // +0x0C (retail STLport list, 4 bytes)
    std::vector<CEngineTextureDecal> EngineDecals;  // +0x10
    long CurrentAllocEntryID;                       // +0x1C
    bool Dirty;                                     // +0x20
    const std::vector<CEngineTextureDecal>& PeekEngineDecals();
};

const std::vector<CEngineTextureDecal>& CTCTextureDecal::PeekEngineDecals()
{
    if (Dirty) {
        EngineDecals.clear();
        std::map<long, CEngineTextureDecal> decalMap;
        for (std::list<CEntry>::iterator it = Decals.begin(); it != Decals.end(); ++it) {
            std::map<long, CEngineTextureDecal>::iterator found = decalMap.find(it->TextureID);
            if (found == decalMap.end()) {
                CEngineTextureDecal decal(it->TextureID);
                decal.OverlaidBlends.push_back(it->DecalDesc);
                decalMap.insert(std::map<long, CEngineTextureDecal>::value_type(it->TextureID, decal));
            }
            else
                found->second.OverlaidBlends.push_back(it->DecalDesc);
        }
        for (std::map<long, CEngineTextureDecal>::iterator it = decalMap.begin(); it != decalMap.end(); ++it)
            EngineDecals.push_back(it->second);
        Dirty = false;
    }
    return EngineDecals;
}