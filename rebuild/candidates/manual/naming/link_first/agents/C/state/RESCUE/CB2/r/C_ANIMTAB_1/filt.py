import glob,re,sys
T='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h/'; O='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ANIMTAB_1/e/'
def src(a): return open(glob.glob(T+f'rebuild/src/compiled/*/*/*_{a}.cpp')[0]).read().replace('\r\n','\n')
def cut(t,name,kw='class'):
    m=re.search(r'(?m)^(class|struct) '+name+r'\b[^;{]*\{',t); assert m,name
    i=t.index('\n};',m.start())+3
    i=t.index('\n',i)+1
    return t[:m.start()]+'@@'+name+'@@\n'+t[i:]
def put(a,t): open(O+a+'.cpp','w').write(t); print(a)
SZ='#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27\n'
ANY=SZ+'#include "engine/CAnimFilterAnyGroup.h"\n'
NOG='#define FABLE_RETAIL_CANIMFILTER\n#define FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY\n'+SZ+'#include "engine/CAnimFilterNoGroup.h"\n'
OFG='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR\n'+SZ+'#include "fable_string.h"\n#include "engine/CAnimFilterOfGroup.h"\n'
def rep(t,n,x): return t.replace('@@'+n+'@@\n',x)
def two(a,d,inc):
    t=src(a); t=cut(cut(t,'CAnimFilterBase'),d); put(a,rep(rep(t,'CAnimFilterBase',inc),d,''))
two('00752640','CAnimFilterNoGroup',NOG); two('0041e6d3','CAnimFilterNoGroup',NOG); two('008e7040','CAnimFilterNoGroup',NOG)
two('00830dd0','CAnimFilterAnyGroup',ANY); two('00970610','CAnimFilterAnyGroup',ANY)
t=src('0090f830'); t=cut(cut(t,'CAnimFilterBase'),'CAnimFilterSit'); t=rep(rep(t,'CAnimFilterBase',ANY),'CAnimFilterSit','').replace('CAnimFilterSit','CAnimFilterAnyGroup'); put('0090f830',t)
for a in '008c36d0 00740540 00742930 008cc280 00743120'.split():
    t=src(a); t=cut(cut(cut(t,'CCharString'),'CAnimFilterBase'),'CAnimFilterOfGroup')
    t=re.sub(r'(?m)^class CCharStringData;\n','',t)
    put(a,rep(rep(rep(t,'CCharString',OFG),'CAnimFilterBase',''),'CAnimFilterOfGroup',''))
def head(a):
    L=src(a).split('\n'); n=next(i for i,l in enumerate(L) if l.startswith('// Leaf')); 
    while n<len(L) and L[n].startswith('//'): n+=1
    return '\n'.join(l for l in L[:n] if l.startswith('//'))+'\n'
put('008350d0',head('008350d0')+ANY+'\nCAnimFilterBase* CAnimFilterAnyGroup::Clone() const\n{\n    return new CAnimFilterAnyGroup;\n}\n')
put('00429a2f',head('00429a2f')+'#pragma optimize("s", on)\n#define FABLE_RETAIL_CANIMFILTER\n#include "engine/CAnimFilterNoGroup.h"\n\nCAnimFilterBase* CAnimFilterNoGroup::Clone() const\n{\n    return new CAnimFilterNoGroup;\n}\n')
put('0073ea70',head('0073ea70')+'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR\n'+SZ+'#include "engine/CAnimFilterOf2Groups.h"\n\nCAnimFilterBase* CAnimFilterOf2Groups::Clone() const\n{\n    return new CAnimFilterOf2Groups(Group1, Group2);\n}\n')
put('0041cce4',head('0041cce4')+'''#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CAnimFilterBase.h"

namespace {
class __declspec(novtable) CFilterScaffold : public CAnimFilterBase { public: CFilterScaffold(); };
CFilterScaffold::CFilterScaffold() { }   // Fidelity: scaffolding, not retail; the base is abstract: a constructor of a derived class makes the compiler write the base's table and deleting destructor
}
''')
put('0073e8f0',head('0073e8f0')+OFG+'''
namespace {
#pragma inline_depth(0)
void* ReferenceConstructor(const CCharString& group) { return new CAnimFilterOfGroup(group); }   // Fidelity: scaffolding, not retail; a call of the constructor, so that the compiler writes it out of line
#pragma inline_depth()
}
''')
CT='''
CAnimFilterOf3Groups::CAnimFilterOf3Groups(const CCharString& group1, const CCharString& group2, const CCharString& group3)
    : Group1(group1)
    , Group2(group2)
    , Group3(group3)
{
    Group1CRC = CCRC::Calc(0, group1.GetAsCharArray(), group1.GetLength());
    Group2CRC = CCRC::Calc(0, group2.GetAsCharArray(), group2.GetLength());
    Group3CRC = CCRC::Calc(0, group3.GetAsCharArray(), group3.GetLength());
}
'''
O3='#define FABLE_RETAIL_CCHARSTRING\n'+SZ+'#include "engine/CCRC.h"\n#include "engine/CAnimFilterOf3Groups.h"\n'
put('0073e0d0',head('0073e0d0')+O3+CT)
KD='''
namespace {
void DestroyOne(CAnimFilterOf3Groups* filter) { filter->CAnimFilterOf3Groups::~CAnimFilterOf3Groups(); }   // Fidelity: scaffolding, not retail; makes the compiler write the implicit destructor
}
'''
put('00739df0',head('00739df0')+O3+KD)
