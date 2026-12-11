// Leaf: ??1?$map@PAVCThing@@PAVCComponent@NUISystem@@U?$less@PAVCThing@@@std@@V?$allocator@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAE@XZ
// The original quest card map stores CThing* keys and NUISystem::CComponent* values.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "stlport/fable_map.h"

class CThing;
namespace NUISystem { class CComponent; }

namespace std {
typedef map<CThing*, NUISystem::CComponent*> QuestMap;
template QuestMap::~map();
}
