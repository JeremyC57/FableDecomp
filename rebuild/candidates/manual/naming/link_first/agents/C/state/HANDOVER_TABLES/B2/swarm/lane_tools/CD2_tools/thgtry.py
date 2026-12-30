# movtry.py ROWFILE OUT: trials for the used copies of ~CScriptGameResourceObjectMovieBase; the row's text with the declared-only pointer destructor removed, with and without switches
import os,sys,re,subprocess,glob
rf,out=sys.argv[1:3]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
for fn,c,d in(('reloc_bindings',0,1),('self_symbols',1,0)):
    for l in open(f'rebuild/oracles/{fn}.tsv'):
        f=l.rstrip('\n').split('\t')
        if len(f)>1 and re.fullmatch('[0-9a-f]{8}',f[d]): AD.setdefault(f[c],int(f[d],16))
AD['??3@YAXPAX@Z']=0xbfe9bc
SF={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
C={'~':('??1CIsThingAlive@NScript@@UAE@XZ',0xe241b0),'G':('??_GCIsThingAlive@NScript@@UAEPAXI@Z',0xcdf160),'t':('??1CScriptThing@@UAE@XZ',0x4aa840)}
NV=lambda t:re.sub(r'^#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE[^\n]*\n','',t,flags=re.M).replace('__declspec(novtable) ','')
D1=lambda t:t.replace('#pragma inline_depth(0)','#pragma inline_depth(1)')
ND=lambda t:re.sub(r'^#pragma inline_depth\([01]?\)[^\n]*\n','',t,flags=re.M)
DD=lambda t:re.sub(r'(#pragma inline_depth\()0(\)[^\n]*\n(?:#endif\n)?inline NScript::CIsThingAlive::~)',r'\g<1>1\2',t)
V={'nv':NV,'d1':D1,'nv+d1':lambda t:NV(D1(t)),'nv+dd':lambda t:NV(DD(t)),'nv+nd':lambda t:NV(ND(t))}
done={l.split('\t')[0] for l in open(out)} if os.path.exists(out) else set(); T=f'{L}/nv/sp/mt{os.getpid()}'
def nz(v): return v and (v[0],tuple((r[0],re.sub(r'^\$.*','$',r[1]),r[2]) for r in v[1]))
def own(n,b):
    k=SF.get(b); f=open('rebuild/src/compiled/'+ent[b]['Source'],errors='replace').read(); m=re.search(r'//\s*Leaf:\s*(\S+)',f)
    if k in n: return k
    if m and m[1] in n: return m[1]
    c=[x for x in n if m and re.match(r'\?'+re.escape(m[1])+'@',x)] if m else []
    return c[0] if len(c)==1 else max(n,key=lambda x:len(n[x][0]))
def st(o,b,ref=None):
    n=g(o); me=own(n,b); s='' if ref is None else 'own '+('SAME' if nz(n.get(me))==nz(ref.get(me)) else 'changed'); 
    return s+''.join(' %s=%s'%(k,'none' if a not in n else 'EQ' if exe(n[a],v)[:5]=='EQUAL' else 'neq') for k,(a,v) in C.items()),n
for b in open(rf).read().split():
    if b in done: continue
    f='rebuild/src/compiled/'+ent[b]['Source'].replace('\\','/'); t=open(f,encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n'); q=T+'.cpp'
    fl=(ent[b].get('CompilerFlags') or '').split(); cc=lambda s,o: subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',s,o]+fl,capture_output=True,text=True).returncode
    if cc(f,T+'h.obj'): r=['HEAD fails']
    else:
        a,h=st(T+'h.obj',b); r=['HEAD'+a]
        for v,x in V.items():
            open(q,'w',encoding='utf-8',errors='surrogateescape').write(x(t)); r.append(v+': '+('FAILS' if cc(q,T+'n.obj') else st(T+'n.obj',b,h)[0]))
    open(out,'a').write(b+'\t'+'\t'.join(r)+'\n')
