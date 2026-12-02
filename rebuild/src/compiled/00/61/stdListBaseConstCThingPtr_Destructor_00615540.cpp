// Leaf: ??1?$_List_base@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAE@XZ
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThing;

namespace std {
template _List_base<const CThing*, allocator<const CThing*> >::~_List_base();
}
