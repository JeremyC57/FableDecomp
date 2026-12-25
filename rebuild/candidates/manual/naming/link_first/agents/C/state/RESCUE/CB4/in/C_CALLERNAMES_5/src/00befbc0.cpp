// CVectorMap<std::pair<long, long>, CEngineTextureDecal, CKeyPairCompareLess<..> >::Insert(const std::pair<long, long>& key, const CEngineTextureDecal& value) -- push {key, value} and mark the map dirty (+0x0d)
// Leaf: ?Insert@?$CVectorMap@U?$pair@JJ@std@@VCEngineTextureDecal@@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@@QAEXABU?$pair@JJ@std@@ABVCEngineTextureDecal@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEFBC0, 96 bytes.
// Name: Insert(key, value) as the PDBs declare it for the other CVectorMap types (engine/CVectorMap.h); the base's push_back 0x00BEF9C0 has this entry type.
// Callees: vector<CCompositeBlendDesc>'s copy constructor 0x005BB346, push_back 0x00BEF9C0, free 0x00BFEA14 (the temporary's blend list).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY        // 0x005BB346
#define FABLE_RETAIL_STLP_DECAL_HEAP                   // pair operator<
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"

typedef std::pair<long, long> TextureDecalKey;
typedef std::pair<TextureDecalKey, CEngineTextureDecal> TextureDecalEntry;
extern template void std::vector<TextureDecalEntry>::push_back(const TextureDecalEntry&);   // 0x00BEF9C0
template void CVectorMap<TextureDecalKey, CEngineTextureDecal, CKeyPairCompareLess<TextureDecalKey, CEngineTextureDecal> >::Insert(const TextureDecalKey&, const CEngineTextureDecal&);
