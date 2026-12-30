// CEngineTextureMorphSet::ClearAll() -- erase all morphs
// Leaf: ?ClearAll@CEngineTextureMorphSet@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CA8B0, length 13 bytes: mov eax,[ecx+4] ; mov edx,[ecx] ; push eax ; push edx ; call erase ; ret
// Callees: std::vector<CEngineTextureMorph>::erase(first, last) @ 0x006CB2D0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_CLEARALL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureMorph.h"

void CEngineTextureMorphSet::ClearAll()
{
    Morphs.erase(Morphs.begin(), Morphs.end());
}
