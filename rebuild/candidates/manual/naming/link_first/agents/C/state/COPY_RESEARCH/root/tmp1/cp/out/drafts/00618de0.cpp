// std::map<long,pair<long,long> >::operator[] -- actual lowerbound/hinted insertion/value reference.
// Leaf: ??A?$map@JU?$pair@JJ@std@@U?$less@J@2@V?$allocator@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@@std@@QAEAAU?$pair@JJ@1@ABJ@Z
// Shape: explicit instantiation of the shared stlport/fable_map.h with the switches of insert_unique(hint) 0x00617D50 and _MAP_ORIGINAL_INSERT_BODY.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"
template std::pair<long, long>& std::map<long, std::pair<long, long> >::operator[](const long&);
