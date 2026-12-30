from b3 import *
import re
H='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CARMOURDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CArmourDef.h"
#include "engine/CCompareDefPointer.h"

typedef std::multimap<CDefPointer<const CArmourDef>, float, CCompareDefPointer<const CArmourDef, float> > TArmourWeights;
'''
for r in('008686e0','008687a0','00868a80'):
    t=ro(r); a=t.index('enum EDamageAttribute {'); b=t.index('#pragma auto_inline(off)'); h=t[:a]
    k=h.index('// Shape:'); h=h[:k]+'// Shape: `weight` is loaded before the lookup; the division by the total weight becomes a multiplication by its reciprocal, taken once.\n// Classes: the shared headers.\n'
    body=t[b:].replace('TDamageAttributeMap','std::map<EDamageAttribute, float>').replace('TObjectAugmentationMap','std::map<EObjectAugmentationType, float>')
    wr(r,h+H+body)
