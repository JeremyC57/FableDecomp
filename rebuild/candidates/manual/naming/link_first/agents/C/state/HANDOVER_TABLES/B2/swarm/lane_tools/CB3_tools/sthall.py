# sthall.py OUT ROW...: over the frozen tree $L/ht (HEAD): does the row's object hold a CScriptThing destructor copy that differs from its home, and does the header switch INLINE_DTOR (s), + IMPLICIT_COPY (c), + IMPLICIT_ASSIGNMENT (i) cure it with the own function unchanged? One line per row; stops at the first form that works
import os,sys,re,subprocess
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC, census_pairs as CP
from objeq_rename import N
ent=CP.catalog('.'); OUT,*R=sys.argv[1:]; T=f'{L}/nv/st'; os.makedirs(T,exist_ok=True); self_={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    c=l.rstrip('\n').split('\t'); self_.setdefault(c[0],c[1] if len(c)>1 else '')
done={l.split('\t')[0] for l in open(OUT)} if os.path.exists(OUT) else set(); D='#define FABLE_RETAIL_CSCRIPTTHING_'
def sect(p):
    s,y=DC.read(p); return {k[2]:(s[i]['size'],s[i]['raw'],[(o,t,N(y[j]['name']) if y[j]['name'][0]!='$' else '$') for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if isinstance(k[2],str) and not k[1].startswith('.debug')}
def cc(r,v,x,fl):
    c=f'{T}/{r}{v}.cpp'; o=c[:-3]+'obj'; open(c,'w').write(x.replace('"../src/','"'+os.getcwd()+'/rebuild/src/'))
    if os.path.exists(o): os.remove(o)
    e=subprocess.run(['nice','-n','12','python3','-I',LT+'/c32x/fx/cc.py',c,o]+fl,capture_output=True,text=True)
    return (sect(o),'') if os.path.exists(o) else (None,(re.findall(r'error [^\n]*',e.stdout+e.stderr) or ['?'])[0][:110])
def neq(r,v,me):
    pk=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',f'{T}/{r}{v}.obj',r,'--leaf='+me,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout
    return {l.split('\t')[-1]:l.split('\t')[2:9] for l in pk.splitlines() if l.startswith('NEQ')}
def put(*a): open(OUT,'a').write('\t'.join(map(str,a))+'\n')
for r in R:
    if r in done or r not in ent: continue
    q='rebuild/src/compiled/'+ent[r]['Source']; t=open(q,encoding='utf-8',errors='replace',newline='').read().replace('\r\n','\n'); fl=(ent[r].get('CompilerFlags') or '').split()
    me=self_.get(r) or (re.findall(r'^// Leaf:\s*(\S+)',t,re.M) or [''])[0]; b,e=cc(r,'0',t,fl)
    if b is None: put(r,'NOOBJ0','','',e); continue
    n0=neq(r,'0',me); th=[k for k in n0 if re.match(r'\?\?(_G|_E|1)CScriptThing@@',k)]
    if not th: put(r,'CLEAN','','',' '.join(k[:70] for k in n0)); continue
    m=re.search(r'^[ \t]*#[ \t]*include "engine/CScriptThing\.h".*\n',t,re.M); pos=m.start() if m else None
    if pos is None:
        m=re.search(r'^[ \t]*#[ \t]*include .*\n',t,re.M); pos=m.start() if m else 0
    tx=t; rm=[]
    for q in (r'^inline CScriptThing::CScriptThing\(const CScriptThing& ?(\w+)\) ?: ?CBaseClass\(\1\), ?PImp\(\1\.PImp\) ?\{ ?\}[^\n]*\n',r'^(?:inline|FABLE_FORCEINLINE) CScriptThing& CScriptThing::operator=\(const CScriptThing& (\w+)\) ?\{ ?PImp ?= ?\1\.PImp; return \*this; ?\}[^\n]*\n'):
        t,k=re.subn(q,'',t,flags=re.M); rm+=[k]
    has='local' if re.search(r'^(class|struct) CScriptThing\s*(:|\{)',t,re.M) else 'hdr'; res=[]
    for v,x in (('s',D+'INLINE_DTOR\n'),('c',D+'INLINE_DTOR\n'+D+'IMPLICIT_COPY\n'),('i',D+'INLINE_DTOR\n'+D+'IMPLICIT_COPY\n'+D+'IMPLICIT_ASSIGNMENT\n')):
        if has=='local': res.append('local class'); break
        o,e=cc(r,v,t[:pos]+x+t[pos:],fl)
        if o is None: res.append(v+':'+e); continue
        n=neq(r,v,me); own=o.get(me)==b.get(me); left=[k for k in n if k in th]; new=[k for k in n if k not in n0]
        if own and not left and not new: put(r,'OK'+(f'-rm{rm[0]}{rm[1]}' if any(rm) else ''),v,' '.join(th),'gone:'+' '.join(k for k in n0 if k not in n and k not in th),'left:'+' '.join(k[:70] for k in n)); break
        res.append(f"{v}:own={own},left={len(left)},new={' '.join(k[:50] for k in new)}")
    else: put(r,'HAND','',' '.join(th),'; '.join(res)); continue
    if has=='local': put(r,'LOCAL','',' '.join(th),'')
    for v in '0sci':
        for x in ('obj','cpp'):
            if os.path.exists(f'{T}/{r}{v}.{x}'): os.remove(f'{T}/{r}{v}.{x}')
