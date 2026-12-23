"""all.py ROOT : whole kit E1_TYPED_1 : typed rows and the five clears of edit.py, dtors.py, companions.py, the callers, CGlobalDef (when callers/cgd/ is there); rows.txt and the table inputs"""
import os,re,sys,glob,json,subprocess
K=os.environ['KEEP']+'/TYPED_1/'; root=sys.argv[1] if len(sys.argv)>1 else '.'; R_=root
code=open(K+'edit.py').read(); i=code.index('for a,s in OUT.items()'); argv=sys.argv; sys.argv=['x',root]; exec(code[:i]); root=R_; K=os.environ['KEEP']+'/TYPED_1/'
LATER='0047c880 0047cae0 0056dfe0 00783d90 00783e20'.split(); NOT_LANDED=('0047c6a0','0056de50','00782fe0')
OUT={a:s for a,s in OUT.items() if BASIS[a][3]!='clear' or a in LATER}
for a in LATER:
    e=BASIS[a][5]; o='that of the landed callee 0x%s.'%e.upper(); assert o in OUT[a],a; OUT[a]=OUT[a].replace(o,'that of the callee 0x%s (_M_erase, named in the same kit).'%e.upper())
for a,s in OUT.items(): open(root+'/'+src(a),'w').write(s)
for f in ('dtors.py','companions.py','extra.py','tests.py'):
    q=subprocess.run([sys.executable,K+f,root],capture_output=True,text=True); print(q.stdout.strip()[:300]); assert q.returncode==0,f+q.stderr
dt,cp,ex=(json.load(open(K+'part_%s.json'%x)) for x in('dt','cp','ex'))
for a in dt['rows']:
    p=root+'/'+src(a); s=open(p).read()
    for e in NOT_LANDED: s=re.sub(r'landed(\s+(?://\s+)?)callee 0x'+e.upper(),r'\1callee 0x'.lstrip()+e.upper(),s); s=re.sub(r'type of the (\s+)//',r'type of the\1//',s).replace('type of the  callee','type of the callee')
    open(p,'w').write(s)
cal=[]
for f in sorted(glob.glob(K+'callers/*.cpp')): a=os.path.basename(f)[:8]; open(root+'/'+src(a),'w').write(open(f).read()); cal.append(a)
man={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'): q=l.split('\t'); man[q[0]]=(q[1],q[2])
have={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace')}
T=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; D=['action\taddress\tsymbol\tbasis\tnote']; L=['address\tname\tevidence']; M=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']
for a in sorted(OUT):
    leaf,kind,mod,name,why,e=BASIS[a]; T.append('\t'.join((a,'ED1','self','self','hand_port',leaf,a,'')))
    if kind=='std':
        D.append('\t'.join(('replace' if a in have else 'add',a,leaf,'one-source:callee-tree','%s::clear over the _M_erase 0x%s. %s No PDB set lists this STLport instance.%s'%(mod.split('::')[1],e.upper(),why,'; was:'+have[a] if a in have else '')))); ev='descriptive (STLport instance): callee 0x'+e.upper()
    else: ev='FableWin.pdb'
    L.append('\t'.join((a,mod+'::'+name,ev))); 
    if man[a]!=(name,mod): M.append('\t'.join((a,mod,name,man[a][0],man[a][1])))
for p in(dt,cp,ex): T+=p['T']; D+=p['D']; L+=p['B']; M+=p['M']
T,D,L,M=([l for l in x if not re.match(r'(?:add\t|replace\t)?0073d860',l)] for x in(T,D,L,M)); q=subprocess.run([sys.executable,K+'mapcopies.py',root],capture_output=True,text=True); print(q.stdout.strip()); assert q.returncode==0,q.stderr
rows=sorted(OUT)+dt['rows']+cp['rows']+ex['rows']+cal+['0076c750','00767da0','007f2dc0']; assert len(rows)==len(set(rows))
for f,x in (('rows.txt',rows),('E1_TYPED_1.tsv',T),('DESCRIPTIVE.tsv',D),('LABELS.tsv',L),('MANIFEST_RELABEL.tsv',M)): open(K+f,'w').write('\n'.join(x)+'\n')
print(len(rows),'rows; self names',len(T)-1,'descriptive',len(D)-1,'relabels',len(M)-1)
