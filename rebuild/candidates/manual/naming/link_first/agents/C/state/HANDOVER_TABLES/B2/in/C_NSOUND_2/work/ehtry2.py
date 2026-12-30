"""ehtry.py: every unwind row of the stopped build through the builder's own proof (objeq_rename, then leafeq --eh) on its objects: which fail and why. Reads only.
second column: the same with a private copy of home_change.py whose list holds the template members too (shows whether the list is the only obstacle); the copy lives in n2/exp and is used by nothing else"""
import os,re,sys,glob,shutil,subprocess
S='SCRATCH'; L=S+'/lanes/CD2/'; O=L+'n2/joinobj/'; FK=L+'b/C_NSOUND_2/_work/obj/funclet_kit'; W=L+'tree/'; KT=W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/'
T5=['00c169d0','00c16b10','00c48800','00c48860','00c48960','00c48de0','00c48df0','00c48f20']
X=L+'n2/exp/'; shutil.rmtree(X); shutil.copytree(KT,X+'coordinator'); p=X+'coordinator/kit/home_change.py'; t=open(p).read(); t=t.replace("MAY = (","MAY = ("+''.join("'%s', "%a for a in T5),1); open(p,'w').write(t)
fk=X+'fk'; shutil.copytree(FK,fk); r=fk+'/rows.txt'; rows=set(open(r).read().split())|set(open(L+'n2/rows.txt').read().split()); open(r,'w').write('\n'.join(sorted(rows))+'\n')
a=open(L+'in/C_NSOUND_2/HOME_CHANGE.tsv').read(); open(fk+'/HOME_CHANGE.tsv','w').write(a+''.join('%s\tNODUPLICATES\tANY\ttemplate member\n'%x for x in T5 if '\n'+x+'\t' not in a)); n=0; bad=[]; ok0=[]
HJ=[x.rstrip('\n').split('\t') for x in open(L+'n2/hand_join.tsv')]
for l in [x for x in open(L+'n2/joined.txt').read().split() if x[:2]=='01']:
    f=glob.glob(W+'rebuild/src/compiled/01/21/*_%s.cpp'%l)[0]; s=open(f).read(); par=re.search(r'_([0-9a-f]{8})\.cpp"',s)[1]; h,k=O+l+'.head.obj',O+l+'.new.obj'
    mp=L+'n2/exp/%s.map'%l; pr=[x for x in HJ if x[0]==l]; open(mp,'w').write('old\tnew\n'+''.join(x[1]+'\t'+x[2]+'\n' for x in pr)); lm=''.join(subprocess.run(['python3',KT+'kit/lmap.py']+a_+[h,k,mp],capture_output=True,text=True).stdout for a_ in ([],['--tables'])); open(mp,'a').write(lm)
    n+=1; q=subprocess.run(['python3',KT+'objeq_rename.py',h,k,mp],capture_output=True,text=True)
    if q.returncode==0: ok0.append(l); continue
    m=[x.split('\t') for x in open(mp).read().splitlines()[1:]]; off=re.search(r'at \+0x([0-9a-fA-F]+) of the parent',s)[1]
    HK=[x.rstrip('\n').split('\t') for x in open(L+'in/C_NSOUND_2/HAND.tsv')]; nm=dict(z.rstrip('\n').split('\t')[:2] for z in open(L+'n2/names.tsv')); hl=next((x[1] for x in HK if x[0]==x[3]==par),nm.get(par)); nl=nm.get(par)
    if not hl:
        from_=[z.split('\t')[1] for z in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace') if z.startswith(par)]; hl=nl=(from_ or [None])[0]
    res=[]
    for K,F in ((KT,FK),(X+'coordinator/',fk)):
        z=subprocess.run(['python3',K+'kit/leafeq.py','--eh','--funclet','0x'+off,'--parent',F,par,h,k,hl,nl,O+l+'.leafmap' if os.path.exists(O+l+'.leafmap') else mp],capture_output=True,text=True); y=[u for u in (z.stdout+z.stderr).splitlines() if not u.startswith('LEAFEQ')]; res.append('PASS' if z.returncode==0 else 'FAIL '+(y or ['?'])[0][:150])
    print(l,par,'|',res[0],'|',res[1])
print(n,'rows; whole object equal under the map:',len(ok0))
