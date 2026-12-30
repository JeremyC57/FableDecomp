# sthmk.py: sources of C_STHINGDTOR_n from uc/sthall.tsv (rows OK*): the switch lines before the row's include of engine/CScriptThing.h, the row's own copies of the header's copy members out. Writes $L/nv/sth/<row>.cpp and uc/sth_ok.txt
import os,re
L=os.environ['L'];os.chdir(os.environ['W']); import sys; sys.path[:0]=[os.environ['LT']+'/naming_batch']
import census_pairs as CP
ent=CP.catalog('.'); D='#define FABLE_RETAIL_CSCRIPTTHING_'; X={'s':D+'INLINE_DTOR\n','c':D+'INLINE_DTOR\n'+D+'IMPLICIT_COPY\n','i':D+'INLINE_DTOR\n'+D+'IMPLICIT_COPY\n'+D+'IMPLICIT_ASSIGNMENT\n'}
os.makedirs(L+'/nv/sth',exist_ok=True); ok=[]; same=0
for l in open(L+'/uc/sthall.tsv'):
    c=l.rstrip('\n').split('\t')
    if not c[1].startswith('OK'): continue
    r=c[0]; t=open('rebuild/src/compiled/'+ent[r]['Source'],encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n')
    m=re.search(r'^[ \t]*#[ \t]*include "engine/CScriptThing\.h".*\n',t,re.M); pos=m.start() if m else None
    if pos is None:
        m=re.search(r'^[ \t]*#[ \t]*include .*\n',t,re.M); pos=m.start() if m else 0
    add=''.join(x+'\n' for x in X[c[2]].splitlines() if not re.search(r'^'+re.escape(x)+r'\b',t,re.M)); same+=add!=X[c[2]]
    if m is None or 'CScriptThing.h' not in m[0]: print(r,'include not direct:',m[0].strip() if m else None)
    for q in (r'^inline CScriptThing::CScriptThing\(const CScriptThing& ?(\w+)\) ?: ?CBaseClass\(\1\), ?PImp\(\1\.PImp\) ?\{ ?\}[^\n]*\n',r'^(?:inline|FABLE_FORCEINLINE) CScriptThing& CScriptThing::operator=\(const CScriptThing& (\w+)\) ?\{ ?PImp ?= ?\1\.PImp; return \*this; ?\}[^\n]*\n'):
        t2=re.sub(q,'',t,flags=re.M)
        if t2!=t and re.search(q,t[:pos],re.M): print(r,'member before include?')
        t=t2
    m=re.search(r'^[ \t]*#[ \t]*include "engine/CScriptThing\.h".*\n',t,re.M) or re.search(r'^[ \t]*#[ \t]*include .*\n',t,re.M)
    t=t[:m.start()]+add+t[m.start():]; open(f'{L}/nv/sth/{r}.cpp','w',encoding='utf-8',errors='surrogateescape').write(t); ok.append(r)
open(L+'/uc/sth_ok.txt','w').write('\n'.join(ok)+'\n'); print(len(ok),'rows; with a switch set already:',same)
