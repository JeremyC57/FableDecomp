#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
extern "C" void __cdecl free(void* block);                 // 0x00BFEA14
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E

class CRGBColour { public: unsigned long Value; };
enum ECompositeBlendType { COMPOSITE_BLEND_NONE };
class CCompositeBlendDesc {                                 // 16 bytes (Ego_r.pdb; PDB class)
public:
    unsigned long       TextureIndex;                       // +0x00
    ECompositeBlendType BlendType;                          // +0x04
    CRGBColour          DiffuseColour;                      // +0x08
    CRGBColour          SpecularColour;                     // +0x0c
};

 // namespace std

class CEngineTextureMorph {                                 // 20 bytes in TLC (PDB class)
public:
    long                                OriginalTextureIndex;   // +0x00
    long                                MorphID;                // +0x04
    std::vector<CCompositeBlendDesc>   Blends;                 // +0x08
    CEngineTextureMorph() : OriginalTextureIndex(0), MorphID(0) {}
};

namespace std {
template CEngineTextureMorph& map<pair<long, long>, CEngineTextureMorph>::operator[](const pair<long, long>&);
}
 // namespace std