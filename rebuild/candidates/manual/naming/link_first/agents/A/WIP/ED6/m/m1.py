"""m1.py : vector rows of 06A on stlport/fable_containers.h. Reads w/06A, writes w/lm"""
import glob,os,re
g=lambda a:glob.glob('w/06A/rebuild/src/compiled/*/*/*%s.cpp'%a)[0]
def rd(a): return open(g(a),encoding='latin1',newline='').read().replace('\r\n','\n')
def wr(a,t):
    q=g(a).replace('w/06A','w/lm'); os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
def cut(t,a,b,new,incl=True):      # replace from the first a to the first b after it
    i=t.index(a); j=t.index(b,i)+(len(b) if incl else 0); return t[:i]+new+t[j:]
VEC='#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // resize(n, value) is called\n#include "stlport/fable_containers.h"\n'
for a in ('00465852','00468f15','0046c31c'):
    t=rd(a); t=cut(t,'namespace std {\ntemplate <class','\n}\n',VEC if a=='00468f15' else VEC.replace('#include','#define FABLE_RETAIL_PALETTE_BUILD_PASS30\n#include')); wr(a,t)
t=rd('0046c2d2'); i=t.index('#pragma optimize'); wr('0046c2d2',t[:i]+'''#pragma optimize("s", on)
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"
#include "engine/CDataOutputStream.h"

template <class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& entries);
template <> void __fastcall GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream& stream, std::vector<CObjectFamilyEntry>& entries)
{
    const long count = entries.size();
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i) {
        const CObjectFamilyEntry& entry = entries[i];
        stream.WriteSLONG(entry.Object);
        stream.WriteFloat((float)entry.Probability);
    }
}
''')
t=rd('0049f3f0'); t=cut(t,'namespace std {\ntemplate <class','\n}\n','#include "stlport/fable_containers.h"\n').replace('extern "C" void __cdecl free(void* p);             // 0x00BFEA14\n',''); wr('0049f3f0',t)
t=rd('0066dbb0'); t=cut(t,'namespace std {\ntemplate<class','\n}\n',''); 
i=t.index('struct IDirect3DSurface9;'); t=t[:i]+VEC+t[i:]; wr('0066dbb0',t)
t=rd('0066eda6'); i=t.index('#pragma optimize'); wr('0066eda6',t[:i]+'''#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
namespace NHeroInformationScreens { class CBase; }
template void std::vector<const NHeroInformationScreens::CBase*>::push_back(const NHeroInformationScreens::CBase* const&);
''')
t=rd('0047c420'); i=t.index('#include <new>'); wr('0047c420',t[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#include "engine/CHeroLogBook.h"
template void std::vector<CHeroLogBook::CQuestObjectiveDesc>::push_back(const CHeroLogBook::CQuestObjectiveDesc&);
''')
t=rd('009e9420').replace('DataBuffer._M_start','DataBuffer.begin()'); t=cut(t,'namespace std {\ntemplate <class','\n}\n',VEC); wr('009e9420',t)
