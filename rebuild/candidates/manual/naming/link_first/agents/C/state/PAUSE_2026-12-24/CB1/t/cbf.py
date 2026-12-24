# cbf.py LIST OUT: v12/cbfb7d.b with the lines of LIST: `#define X` before the first FABLE define, `-X` removes `#define X`, the rest before GFGetPDefinitionManager
import sys,os,re
L=os.environ['L']; t=open(L+'/v12/cbfb7d.b',newline='',encoding='latin1').read(); nl='\r\n' if '\r\n' in t else '\n'; x=[];d=[]
for l in open(sys.argv[1]).read().split('\n'):
    if l.startswith('#define'): d.append(l)
    elif l.startswith('@d '):
        n=l.split()[1]; i=[k for k in range(len(t)) if t.startswith(n+'(',k) and '__fastcall' in t[t.rfind(nl,0,k):k]][0]; a=t.rfind(nl,0,i)+len(nl); e=t.index(nl,i); b=t.index(nl+'}',i)+len(nl)+1+len(nl); s=t[a:e]; j=s.split('//')[0].rindex(')')+1; t=t[:a]+s[:j]+';'+s[j:]+nl+t[b:]
    elif l.startswith('@y '):
        n=l.split()[1]; i=t.index(n); assert t.count(n+'(const CCharString& name, CC')+t.count(n+'(CCharString& text, std')==1; i=[k for k in range(len(t)) if t.startswith(n+'(',k) and t.rfind(nl,0,k)>=0 and '__fastcall' in t[t.rfind(nl,0,k):k]][0]; a=t.rfind(nl,0,i)+len(nl); b=t.index(nl+'}',i)+len(nl)+1+len(nl); t=t[:a]+'#pragma optimize("y", off)   // this helper has a frame pointer in retail'+nl+t[a:b]+'#pragma optimize("y", on)'+nl+t[b:]
    elif l.startswith('-'):
        n=re.subn(r'#define '+l[1:].split()[0]+r'\b[^\r\n]*\r?\n','',t); assert n[1]==1,l; t=n[0]
    elif l.startswith('@strspeed'):
        a='#include "fable_string.h"'; assert t.count(a)==1; t=t.replace(a,'#pragma optimize("t", on)'+nl+a+nl+'#pragma optimize("s", on)')
    elif l.startswith('@e '): t=t.rstrip('\r\n')+nl+l[3:]+nl
    elif l.startswith('@s '): x+=open(L+'/v12/sp/'+l.split()[1]).read().rstrip('\n').split('\n')
    elif l.strip(): x.append(l)
a='CDefinitionManager* GFGetPDefinitionManager();'; assert t.count(a)==1; t=t.replace(a,nl.join(x)+nl+a)
b='#define FABLE_RETAIL_CRGBCOLOUR_CTOR_FORCEINLINE'; assert t.count(b)==1
if d: t=t.replace(b,nl.join(d)+nl+b)
open(sys.argv[2],'w',newline='',encoding='latin1').write(t)
