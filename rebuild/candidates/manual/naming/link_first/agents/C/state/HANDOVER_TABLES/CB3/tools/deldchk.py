# deldchk.py ROWS OUT: for each deleting destructor (uc/deld.tsv) its thin parent as it is at HEAD: does the object hold ??_GX, equal to Fable.exe at the row's address, and does the table pass?
import os,sys,subprocess,re
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/pk_all']
import decl_check as DC, census_pairs as CP, pk_all as P
ent=CP.catalog('.'); D={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(L+'/uc/deld.tsv')}; O=L+'/nv/deld'; os.makedirs(O,exist_ok=True); GW=os.environ['S']+'/wt_cb3_t'
rf,out=sys.argv[1:3]; done={l.split('\t')[0] for l in open(out)} if os.path.exists(out) else set()
for a in open(rf).read().split():
    if a in done: continue
    par,g=D[a][2],D[a][5]; o=f'{O}/{par}.obj'
    if not os.path.exists(o): subprocess.run(['nice','-n','12','timeout','60','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[par]['Source'],o]+(ent[par].get('CompilerFlags') or '').split(),capture_output=True)
    if not os.path.exists(o): r=[a,par,'NOOBJ','','']
    else:
        sy,se,raw,rel=P.coff(o); f=P.functions(sy,se)
        if g not in f: st='NONE'
        else:
            s,x,y,c=f[g]; b=bytearray(raw(s)[x:y]); e=bytearray(P.rd(int(a,16),len(b))); T=[]
            for off,n,ty in rel(s):
                if x<=off<y:
                    t=P.target_of(ty,int(a,16),off-x,bytes(e),bytes(b)); T.append((n,'%08x'%t if t else '?'))
            for off,n,ty in rel(s):
                if x<=off<y: b[off-x:off-x+4]=e[off-x:off-x+4]
            st=('EQ' if b==e else 'DIFF')+f' {len(b)}'
        v=subprocess.run(['python3',LT+'/coordinator/vtgate2.py',o],capture_output=True,text=True,cwd=GW,env={**os.environ,'W':GW,'FABLE_ROOT':GW}).stdout.splitlines()
        r=[a,par,st,str(T) if g in f else '',(v[-1] if v else '?')+' '+' | '.join(l.strip()[:170] for l in v if ' BAD ' in l)]
    open(out,'a').write('\t'.join(r)+'\n')
