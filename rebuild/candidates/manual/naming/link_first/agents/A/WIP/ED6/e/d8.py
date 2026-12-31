# 00675c00: CHeroAbilityStatWeight from the shared header; its compiler-made operator= is expanded and calls the tree's operator= 0x0046230E
import sys; sys.path.insert(0,'.')
from ed import ed
ed('w/06','00675c00',('''class CHeroAbilityStatWeight { public:             // map<EHeroTrainableStatType,float> StatWeights (12 bytes)
    void* m_head; unsigned long m_size; unsigned long m_compare;
    CHeroAbilityStatWeight& operator=(const CHeroAbilityStatWeight& other);   // 0x0046230E
};
''','''#include "engine/CHeroAbilityStatWeight.h"          // its compiler-made assignment is expanded: the tree's operator= 0x0046230E
'''),('#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n','#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n#define FABLE_RETAIL_CCREATUREDEF_TRANSFER            // CHeroAbilityStatWeight with its map member\n'),
('vector<CDefString>::operator= @ 0x0046078C, CHeroAbilityStatWeight::operator=','vector<CDefString>::operator= @ 0x0046078C, _Rb_tree<EHeroTrainableStatType, ..>::operator='))
