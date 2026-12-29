# proof.py KIT.. : the proof of respell_batch.build() (objeq_rename, else leafeq with the pairs of HAND.tsv; pk_all copies gained) on the trial objects. No compile; EH funclet rows are left out
import sys,os,re,pickle,subprocess,collections,tempfile
sys.dont_write_bytecode=True; S='@S@/'; A=S+'lanes/ahead/'; R='/home/user/FableDecomp'; os.chdir(R); os.environ.update(FABLE_ROOT=R,W=R,S=S[:-1],PYTHONDONTWRITEBYTECODE='1',FABLE_EXE=S+'dl/game/Fable The Lost Chapters/Fable.exe'); ks=sys.argv[1:]
sys.path.insert(0,R+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); sys.argv=['x']; import respell_batch as RB; P_,_=pickle.load(open(A+'P.pkl','rb')); sh=RB.sh; ss=RB.self_lines(); ent=RB.CP.catalog(R)
for K in ks:
    k,L,f=next(l.split() for l in open(A+'kits.txt') if l.split()[0]==K); I=A+f'in/{K}/' if os.path.isdir(A+f'fixin/{K}') and os.path.isdir(A+f'in/{K}') else S+f'lanes/{L}/in/{K}/'; H=S+(f'lanes/CB3/nv/vtp/{K}/h/' if L=='CB3' else f'lanes/CD2/{f}/obj/h/'); N=H[:-2]+'n/'
    hand=collections.defaultdict(list); [hand[q[0]].append((q[1],q[2],q[3])) for q in (l.split('\t') for l in open(I+'HAND.tsv').read().split('\n')[1:] if l)]; rows=os.environ.get('ROWS','').split() or open(I+'rows.txt').read().split(); O=tempfile.mkdtemp(dir=A); n=collections.Counter(); out=[]
    for o in rows:
        ht=open('rebuild/src/compiled/'+ent[o]['Source'],errors='replace').read(); nt=open(I+f'src/{o}.cpp',errors='replace').read() if os.path.exists(I+f'src/{o}.cpp') else ht
        if RB.FR.is_funclet(ht): n['funclet, not run']+=1; continue
        ho,no=H+o+'.obj',N+o+'.obj'
        if not(os.path.exists(ho) and os.path.exists(no)): n['no object']+=1; out.append((o,'no trial object')); continue
        hs=P_.get(o+'#self') or ''; mp=[]
        for a,b,t in hand.get(o,[]):
            if (a,b) in [(x[0],x[1]) for x in mp]: continue
            mp.append((a,b,dict(self='y' if a==hs else 'n',target=t)))
        hl=RB.head_leaf(o,P_,nt,mp) or ss.get(o,''); mf=O+'/m'; open(mf,'w').write('old\tnew\n'+''.join('%s\t%s\n'%x[:2] for x in mp)); KT=RB.KT
        lm=sh(['python3',KT+'/lmap.py',ho,no,mf]).stdout; open(mf,'a').write(sh(['python3',KT+'/lmap.py','--tables',ho,no,mf]).stdout)
        r=sh(['python3',RB.CO+'/objeq_rename.py',ho,no,mf]); nl=dict(x[:2] for x in mp).get(hl,hl)
        if r.returncode==0: n['objeq']+=1
        else:
            sm,ca=RB.leafeq_plan(mp,hl,True)
            if sm is None: n['REVERT']+=1; out.append((o,'no self pair',(r.stdout.strip().splitlines() or ['?'])[-1][:160])); continue
            open(O+'/l','w').write('old\tnew\n'+''.join('\t'.join(c)+'\n' for c in ca)+lm); r2=sh(['python3',KT+'/leafeq.py','--retail-addr',o,ho,no,sm[0],sm[1],O+'/l'])
            if r2.returncode: n['REVERT']+=1; out.append((o,'leafeq',' | '.join((r2.stdout or r2.stderr).strip().splitlines()[:4])[:420])); continue
            n['leafeq']+=1
        pk=RB.LT+'/pk_all/pk_all.py'; q=lambda ob,lf:sh(['python3','-I','-B',pk,ob,o,'--leaf='+lf,'--tsv']).stdout; neq=lambda t:{(z[2],z[-1]) for z in (l.split('\t') for l in t.splitlines()) if z and z[0]=='NEQ' and len(z)>2}
        hk,nk=q(ho,hl),q(no,nl); g=neq(nk)-neq(hk)
        for w,x,lf in (('HEAD',hk,hl),('new',nk,nl)):
            if 0 and not RB.leaf_named(x,lf): out.append((o,'pk_all finds no own function in the object',w,lf[:120])); n['pk leaf']+=1
        for x in sorted(g): out.append((o,'NEQ copy gained (names not mapped)',x[0],x[1][:200])); n['gained']+=1
    print('=====',K,dict(n)); [print('  ',*x) for x in out]; sys.stdout.flush(); RB.shutil.rmtree(O)
