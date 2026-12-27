import re,sys
X='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR_2/x/'
BO='#define FABLE_RETAIL_BASE_OBJECT\n#include "engine/CBaseObject.h"\n'
def IP(*sw): return ''.join('#define FABLE_RETAIL_CINTELLIGENTPOINTER%s\n'%s for s in ('',)+sw)+'#include "engine/CIntelligentPointer.h"\n'
A='_ASSIGN'; AF='_ASSIGN_FORCEINLINE'
class T:
    def __init__(s,a): s.a=a; s.t=open(X+a+'.head.cpp').read()
    def R(s,a,b,n=1):
        assert s.t.count(a)==n,(s.a,a,s.t.count(a)); s.t=s.t.replace(a,b); return s
    def cut(s,a,b,n=''):
        i=s.t.index(a); j=s.t.index(b,i); s.t=s.t[:i]+n+s.t[j:]; return s
    def dropstruct(s,a):
        i=s.t.index(a); j=s.t.index('};\n',i)+3; s.t=s.t[:i]+s.t[j:]; return s
    def w(s,v): open(X+s.a+'.'+v+'.cpp','w').write(s.t); return s
