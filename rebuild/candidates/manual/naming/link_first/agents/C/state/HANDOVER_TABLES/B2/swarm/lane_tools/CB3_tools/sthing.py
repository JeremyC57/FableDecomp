# sthing.py KIT ROW...: the used copy of ??_GCScriptThing: compile the kit's staged source (KIT = - : HEAD's) with the header switch FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR (s), the same with the two implicit switches (c: copy, i: copy and assignment); own function equal to the kit's object? do the copies equal their homes?
import os,sys,re,subprocess
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC, census_pairs as CP
from objeq_rename import N
ent=CP.catalog('.'); K,*R=sys.argv[1:]; T=f'{L}/nv/st'; os.makedirs(T,exist_ok=True)
def sect(p):
    s,y=DC.read(p); return {k[2]:(s[i]['size'],s[i]['raw'],[(o,t,N(y[j]['name']) if y[j]['name'][0]!='$' else '$') for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if isinstance(k[2],str) and not k[1].startswith('.debug')}
for r in R:
    p=ent[r]['Source']; q=f"{os.environ['KITS']}/{K}/stage/rebuild/src/compiled/{p}"; q=q if os.path.exists(q) else 'rebuild/src/compiled/'+p
    t=open(q,encoding='utf-8',errors='replace',newline='').read().replace('\r\n','\n'); fl=(ent[r].get('CompilerFlags') or '').split(); O={}
    m=re.search(r'^[ \t]*#[ \t]*include "engine/CScriptThing\.h".*\n',t,re.M); D='#define FABLE_RETAIL_CSCRIPTTHING_'
    if not m: print(r,'NO INCLUDE'); continue
    V={'0':t}; X={'s':D+'INLINE_DTOR\n','c':D+'INLINE_DTOR\n'+D+'IMPLICIT_COPY\n','i':D+'INLINE_DTOR\n'+D+'IMPLICIT_COPY\n'+D+'IMPLICIT_ASSIGNMENT\n'}
    for k in X: V[k]=t[:m.start()]+X[k]+t[m.start():]
    for v,x in V.items():
        c=f'{T}/{r}{v}.cpp'; o=c[:-3]+'obj'; open(c,'w').write(x.replace('"../src/','"'+os.getcwd()+'/rebuild/src/'))
        if os.path.exists(o): os.remove(o)
        e=subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py',c,o]+fl,capture_output=True,text=True); O[v]=sect(o) if os.path.exists(o) else None
        if O[v] is None: print(r,v,'NO OBJECT',(e.stdout+e.stderr)[-200:])
    me=[l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if l.startswith(r)]+re.findall(r'^// Leaf:\s*(\S+)',t,re.M); me=me[0]
    for v in V:
        if v=='0' or not O[v] or not O['0']: continue
        pk=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',f'{T}/{r}{v}.obj',r,'--leaf='+me,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout
        print(r,v,'own',O[v].get(me)==O['0'].get(me),'changed',[k for k in sorted(set(O[v])|set(O['0'])) if O[v].get(k)!=O['0'].get(k)][:6],'NEQ',[l.split('\t')[-1][:60] for l in pk.splitlines() if l.startswith('NEQ')],flush=True)
