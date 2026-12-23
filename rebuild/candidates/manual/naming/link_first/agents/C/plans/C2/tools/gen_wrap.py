# group P2: the persistence wrappers' virtual members are private (EAE); three rows with a wrong class
import json
from kits import *
I=src_index();rel=lambda a:I[a][len(W)+1:];D=inp();o=[];sf=[];M=[];hand=[]
def E(a,old,new,c=1):o.append(dict(file=rel(a),row=a,old=old,new=new,count=c))
for i in list(range(160,164))+list(range(167,171))+[173,174]+list(range(176,180))+list(range(182,186))+list(range(188,192)):
    d=D[i];a=d['addr'];assert d['landed'].replace('@UAE','@EAE',1)==d['used'],i
    E(a,'                          // +0x4\n    virtual long Size();\n','                          // +0x4\nprivate:\n    virtual long Size();\n');sf.append((a,d['used']));M.append((a,d['landed'],d['used']))
for i,c in((156,'CArenaCreatureDef'),(181,'CFeatDef')):
    d=D[i];a=d['addr']
    t=open(I[a]).read();n=t.count('CPersistContext_TransferableVectorGenericType')
    E(a,'CPersistContext_TransferableVectorGenericType','CPersistContext_TransferableVectorOfSubComponentsGenericType',n)
    code=''.join(l for l in t.splitlines(1) if 1)
    old='    virtual void TransferOut(CPersistContext& context, CCharString& out, long index)%s;\n    virtual void TransferIn(CPersistContext& context, CStringParser& parser, long index)%s;\n'
    new='    virtual bool AreDefaultValsApplied(long index)%s;\n    virtual void SetDefaultValsApplied(long index, bool applied)%s;\n    virtual void Transfer(CPersistContext& context, long index)%s;\n'
    for z in(' = 0',''):E(a,old%(z,z),new%(z,z,z))
    E(a,'class CPersistContext_TransferableVector : public','class CPersistContext_TransferableVectorOfSubComponents : public')
    E(a,'    CPersistContext_TransferableVector(std::vector<T>& v)','    CPersistContext_TransferableVectorOfSubComponents(std::vector<T>& v)')
    E(a,'template <class T> long CPersistContext_TransferableVector<T>::Size()','template <class T> long CPersistContext_TransferableVectorOfSubComponents<T>::Size()')
    E(a,'template long CPersistContext_TransferableVector<%s>::Size();'%c,'template long CPersistContext_TransferableVectorOfSubComponents<%s>::Size();'%c)
    sf.append((a,d['used']));M.append((a,d['landed'],d['used']))
a='00f334c0';t=open(I[a]).read();k=t.index('struct EWeaponClass')
E(a,t[k:],'''#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext_TransferableVector.h"

template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size, T());
}
template void CPersistContext_TransferableVector<CDefString>::Resize(long);
''')
sf.append((a,D[175]['used']));M.append((a,D[175]['landed'],D[175]['used']))
R='?resize@?$vector@VCDefString@@V?$allocator@VCDefString@@@std@@@std@@QAEXIABVCDefString@@@Z'
M.append(('-','?mv@Alloc@@QAEPAUEWeaponClass@@PAU2@PAI@Z',R))
kit('P2',sf,[('004658df',R,[a])])
json.dump(M,open(ME+'/tmp/P2.names.json','w'))
with open(ME+'/edits/P2.jsonl','w') as f:
    for e in o:f.write(json.dumps(e)+'\n')
print(len(sf))
