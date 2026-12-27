import re
t=open('007c21a0.cpp',newline='').read(); assert '\r\n' not in t
i=t.index('typedef CIntelligentPointer<const CThing> CPtr;'); j=t.index('class CThingShotDef {')
t=t[:i]+'typedef CIntelligentPointer<const CThing> CPtr;\n#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH\n#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE\n#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST\n#include "stlport/fable_containers.h"\n#include "stlport/targeting_algorithms.h"\n'+t[j:]
t=t.replace('    CPtrVector HitThingsList;                   // +0x14','    std::vector<CPtr> HitThingsList;            // +0x14')
t=t.replace('HitThingsList.erase(remove(','HitThingsList.erase(std::remove(')
open('007c21a0.cpp','w',newline='').write(t)
