from newtext import *
from ed import ed
S0='w/C_ONE_02'
def e(a,*s): ed(S0,a,*s,base='stage')
D='#define FABLE_RETAIL_'
e('0079f680',(D+'CTCWILLLIGHTNING_CLASS\n',D+'CTCWILLLIGHTNING_CLASS\n'+D+'CINTELLIGENTPOINTER\n'+D+'CWILLBUTTONHELPERTIMER_SETAICASTING\n'))
e('00940bd0',('#include "engine/CIntelligentPointer.h"\n','#include "engine/CThing.h"\n#include "engine/CIntelligentPointer.h"\n'),(D+'CWORLD\n',D+'CWORLD\n'+D+'CTHING\n'))
e('00968230',(D+'CAISTATEGROUPBASE_AIACTIONS\n',D+'CAISTATEGROUPBASE_MEALACTIONS\n'),('#include "engine/EAIAction.h"\n','#include "engine/EAIAction.h"\n#include "engine/EMovementType.h"\n'),('orientation.Forward','orientation.GetForward()'))
e('00984b40',('.Magnitude()','.GetMagnitude()'))
e('0098b280',(D+'STLP_VECTOR\n',''))
e('00995eb0',('''    const CArray<char>& data = reinterpret_cast<const CArray<char>&>(stream.Data);
    Write(data.size() != 0 ? (const void*)data.begin() : (const void*)&data, data.size());
''','''    const CArray<char>& data = reinterpret_cast<const CArray<char>&>(stream.Data);
    Write(data.GetAsCArray(), data.size());
'''))
e('009fd1e0',(D+'CGRAPHICDATABANK_GRAPHICHEADER_SAVE\n',D+'CGRAPHICDATABANK_SURFACECOMPOSITION\n'+D+'CGRAPHICDATABANK_GRAPHICHEADER_SAVE\n'))
t=text(S0+'/'+src('008a80f0')); 
k=D+'CTHING\n'+D+'CTHING_GETTC_EXPANDED\n'+D+'CTHING_GETSCRIPTTHING\n'+D+'CTCBASE\n'+D+'CINTELLIGENTPOINTER\n'+D+'CCHARSTRING\n'+D+'STLP_LIST\n'+D+'CTCFOLLOWED\n'
assert k in t; t=t.replace(k,'').replace('#include "engine/CBaseClass.h"',k.replace('GETSCRIPTTHING','STATEACCESS')+'#include "engine/CBaseClass.h"',1)
open(S0+'/'+src('008a80f0'),'w',encoding='latin1',newline='').write(t)
