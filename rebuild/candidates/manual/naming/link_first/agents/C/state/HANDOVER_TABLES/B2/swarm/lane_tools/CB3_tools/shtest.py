# shtest.py SHADOWDIR OUT ROWFILE [SYMBOLPREFIX=ADDR ...]: compile landed rows as they are and with a shadow include folder in front; per row: changed sections, own function equal?, and whether each named copy equals Fable.exe at ADDR. Appends to OUT, resumes.
import os,sys,re,subprocess
sh,out,rf,*sy=sys.argv[1:]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
for fn,c,d in(('reloc_bindings',0,1),('self_symbols',1,0)):
    for l in open(f'rebuild/oracles/{fn}.tsv'):
        f=l.rstrip('\n').split('\t')
        if len(f)>1 and re.fullmatch('[0-9a-f]{8}',f[d]): AD.setdefault(f[c],int(f[d],16))
AD['??3@YAXPAX@Z']=0xbfe9bc
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
from objeq_rename import N
def sect(p):
    s,y=DC.read(p); return {k:(s[i]['size'],s[i]['raw'],[(o,t,N(y[j]['name']) if y[j]['name'][0]!='$' else '$') for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if not k[1].startswith('.debug')}
SF={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    f=l.rstrip('\n').split('\t'); SF[f[0]]=f[1]
done={l.split('\t')[0] for l in open(out)} if os.path.exists(out) else set(); T=f'{L}/nv/sp/{os.getpid()}'
def cc(b,o,x):   # x: folders in front of rebuild/include (FABLE_HDR_OVERLAY)
    r=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[b]['Source'],o]+(ent[b].get('CompilerFlags') or '').split(),capture_output=True,text=True,env={**os.environ,**({'FABLE_HDR_OVERLAY':x[0]} if x else {})}); return r.returncode,r.stdout
for b in open(rf).read().split():
    if b in done or b not in ent: continue
    r0,_=cc(b,T+'.h.obj',[]); r1,m=cc(b,T+'.n.obj',[sh])
    if r0 or r1: res='FAIL %d %d'%(r0,r1); d=' '.join(m.split('\n')[1:3])[:300]
    else:
        H,Q=sect(T+'.h.obj'),sect(T+'.n.obj'); D=[('gone' if k not in Q else 'new' if k not in H else 'names' if H[k][:2]==Q[k][:2] else 'BYTES')+' '+str(k[2]) for k in sorted(set(H)|set(Q),key=str) if H.get(k)!=Q.get(k)]
        me=SF.get(b,'?'); res='OWNCHANGED' if any(x.split(' ',1)[1]==me for x in D) else 'ok'; n0,n1=g(T+'.h.obj'),g(T+'.n.obj'); e=[]
        for s in sy:
            p,a=s.rsplit('=',1)
            for k in sorted(set(n0)|set(n1)):
                if k.startswith(p): e.append('%s: %s -> %s'%(k[:40],*(('-' if k not in n else exe(n[k],int(a,16))[:60]) for n in(n0,n1))))
        d='; '.join(D)+'\t'+'; '.join(e)
    open(out,'a').write(f'{b}\t{res}\t{d}\n')
