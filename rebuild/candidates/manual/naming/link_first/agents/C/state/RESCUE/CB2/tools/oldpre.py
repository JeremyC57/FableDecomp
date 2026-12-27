"""oldpre.py KIT : before the build, the table lines that respell_batch's residual_ok will keep without a word (first case C_STATICS_2, 2026-12-27: `mine` holds only staged files, so a kit row
whose own file does not change counts as an outside row that still binds the old spelling). Reads r/KIT/pairs.tsv (row, old, new, address), the landed table and census/cache at the head of wt_cb2_g.
Prints OLDPRE per line; ready texts go to r/KIT/oldpre_TABLE_ADD.tsv, _RESIDUAL_ADD.tsv. Exit 1 when a line is open that extra/KIT/TABLE_ADD.tsv does not delete."""
import sys,os,re,subprocess,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K=sys.argv[1]; T=S+'/wt_cb2_g'; R=L+'/r/'+K
sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import census_pairs as CP
rd=lambda p:[l.split('\t') for l in open(p,encoding='utf-8').read().splitlines()] if os.path.exists(p) else []
P,miss=CP.pairs(T,S+'/census/cache'); B=CP.binders(P)
inn=set(open(R+'/in.txt').read().split()); done=collections.defaultdict(set)
for q in rd(R+'/pairs.tsv'):
    if len(q)>3 and q[1]!=q[2] and re.fullmatch('[0-9a-f]{8}',q[3]): done[(q[1],q[3])].add(q[0])
tab={(q[0],q[1].lower()):q[2] for q in rd(T+'/rebuild/oracles/reloc_bindings.tsv')[1:] if len(q)>2}
src={}
for l in open(T+'/rebuild/CATALOG.txt',encoding='utf-8',errors='replace') if os.path.exists(T+'/rebuild/CATALOG.txt') else []: pass
ls=subprocess.run(['git','-C',T,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
a_of=lambda p:(re.search(r'_([0-9a-f]{8})\.cpp$',p) or [None,None])[1]
unst={a for a in inn if not (os.path.exists(R+'/patches/%s.patch'%a) and os.path.getsize(R+'/patches/%s.patch'%a))}
have={(q[1],q[2]) for q in rd(L+'/extra/%s/TABLE_ADD.tsv'%K) if q[0]=='delete'}; n=0; ta=[]; ra=[]
for (x,t),os_ in sorted(done.items()):
    if (x,t) not in tab: continue
    b=B.get((x,t),set())
    if (b-os_) or (P.get(t+'#self')==x and t not in inn): continue
    dm=subprocess.run(['llvm-undname',x],capture_output=True,text=True).stdout.strip().splitlines()
    m=(re.search(r'(\w+)::(~?\w+)\(',dm[-1]) or re.search(r'(\w+)::(\w+)$',dm[-1])) if dm else None
    pat=r'\b%s::%s\b'%m.groups() if m else re.escape(x)
    hits=subprocess.run(['grep','-rlE',pat,'rebuild/src/compiled'],cwd=T,capture_output=True,text=True).stdout.split()
    bad=sorted(a for a in map(a_of,hits) if a in unst and a in b)
    if not bad: continue
    n+=(x,t) not in have; print('OLDPRE',K,x[:150],t,'witness',tab[(x,t)],'binders',len(b),'unstaged kit rows with the text',' '.join(bad),'| in TABLE_ADD' if (x,t) in have else '| OPEN')
    ta.append('delete\t%s\t%s\t%s\tevery binder of this spelling is respelt (%s); respell_batch leaves the line, because it takes the kit rows without a staged file (%s) for rows outside the kit\n'%(x,t,tab[(x,t)],','.join(sorted(b)),','.join(bad)))
    ra.append('%s\tthe text census greps `%s`; %s are rows of this kit without a staged file; the object census (census cache pairs at HEAD) shows no row outside the kit that binds this spelling at 0x%s\n'%(x,pat.replace('\\b',''),', '.join('0x'+a.upper() for a in bad),t.upper()))
open(R+'/oldpre_TABLE_ADD.tsv','w').writelines(ta); open(R+'/oldpre_RESIDUAL_ADD.tsv','w').writelines(ra)
print('OLDPRE %s old pairs %d kit rows %d without a staged file %d, census misses %d, open lines %d'%(K,len(done),len(inn),len(unst),len(miss),n)); sys.exit(n>0)
