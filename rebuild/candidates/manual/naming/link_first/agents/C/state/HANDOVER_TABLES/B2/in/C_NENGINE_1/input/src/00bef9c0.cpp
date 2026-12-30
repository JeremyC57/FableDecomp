// std::vector<std::pair<std::pair<long, long>, CEngineTextureDecal> >::push_back(const value_type& x) -- append a 28-byte {key, decal} entry: copy-construct it in place when there is room, else hand it to _M_insert_overflow
// Leaf: ?push_back@?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$allocator@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@@2@@std@@QAEXABU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF9C0, 87 bytes, `ret 4`. Caller: CVectorMap<..>::Insert 0x00BEFBC0.
// Callees: vector<CCompositeBlendDesc>'s copy constructor 0x005BB346, _M_insert_overflow 0x00BEF830.
// Shape: STLport 4.6 push_back; the entry's implicit copy runs word by word before the vector copy, the empty tag is homed in the dead argument slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY        // 0x005BB346
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY    // 0x00BEF830
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"

typedef std::pair<std::pair<long, long>, CEngineTextureDecal> TextureDecalEntry;
template void std::vector<TextureDecalEntry>::push_back(const TextureDecalEntry&);
