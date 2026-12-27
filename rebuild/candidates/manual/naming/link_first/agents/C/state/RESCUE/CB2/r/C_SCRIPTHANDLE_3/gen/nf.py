R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/'
H='//@ /O2 /Oy /W3\n'; w=lambda a,k,t: open(R+'var/%s.%s.cpp'%(a,k),'w').write(H+t)
MF='#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR\n'
for a in ('00d29db0','00d2a180'):
    t=open(R+'e/%s.cpp'%a).read(); i=t.index('#include "fable_string.h"')
    w(a,'0',t); w(a,'m',t[:i]+MF+t[i:]); w(a,'M',t[:i]+MF.replace('_CTOR','')+t[i:])
a='00f051d0'; t=open(R+'e/%s.cpp'%a).read(); w(a,'0',t)
HT='#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31\n'; assert HT in t
B='inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }\ninline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }\n'
c='inline CScriptThing::CScriptThing(const CScriptThing& other)'
w(a,'d',t.replace(HT,'').replace(c,B+c)); w(a,'c',t.replace(HT,'').replace(c,B+'inline CScriptThing::CScriptThing() { }\n'+c))
w(a,'e',t.replace(HT,'').replace(c,B+'inline CScriptThing::CScriptThing() { }\ninline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { CBaseClass::operator=(other); PImp=other.PImp; return *this; }\n'+c))
