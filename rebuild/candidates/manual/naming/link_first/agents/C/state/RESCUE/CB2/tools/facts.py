"""facts.py CMPDIR ROWFILE RENFILE PATCH : facts for a kit's README (objects <row>.head.obj / .new.obj; run in the trial tree): names and their PDB sets, table slots wrong before / now, tables, selection changes, copies gained and lost, Leaf / Flags lines"""
import sys,os,re,glob,subprocess
D,RF,NF,PF=sys.argv[1:5]; L=os.environ['L']; LT=os.environ['LT']; R=open(RF).read().split(); N=dict(l.strip().split('=',1) for l in open(NF) if '=' in l)
sh=lambda *a: subprocess.run(a,capture_output=True,text=True).stdout
P={}
for k in('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    t=open('ghidra_out/%s.tsv'%k,encoding='utf-8',errors='replace').read()
    for a,n in N.items():
        if re.search(r'(^|[\s])'+re.escape(n)+r'($|[\s])',t): P.setdefault(a,[]).append(k.split('_')[0])
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import pdbraw   # the raw files: ghidra_out's lists leave publics out, and egod_carved_names.tsv holds only names that stand in neither of the other two (2026-12-27)
for a,n in N.items():
    if pdbraw.sets(n): P[a]=pdbraw.sets(n)
print('## names'); [print(a,n,'|',' '.join(P.get(a,['NONE']))) for a,n in N.items()]
print('## tables'); x=y=o=0; e=dict(os.environ); open(D+'/facts_self.tsv','w').write(''.join('%s\t%s\n'%z for z in N.items())); e['VTG_EXTRA']=D+'/facts_self.tsv'
def vt(p,e): return subprocess.run(['python3',LT+'/coordinator/vtgate2.py',p],capture_output=True,text=True,env=e).stdout
from concurrent.futures import ThreadPoolExecutor
def f(a):
    h='%s/%s.head.obj'%(D,a); n='%s/%s.new.obj'%(D,a); return a,(vt(h,os.environ) if os.path.exists(h) else ''),vt(n,e)
with ThreadPoolExecutor(2) as E:
    for a,h,n in E.map(f,R):
        bh=len(re.findall(r'(?m)^  \d+ BAD ',h)); bn=len(re.findall(r'(?m)^  \d+ BAD ',n)); x+=bh; y+=bn; q='??_7' in n; o+=q
        if q or bh: print(a,'before',bh,'now',bn,' '.join(sorted(set(re.findall(r'retail (\w+)',n)))),'' if 'GATE2 OK' in n or not q else 'BAD')
print('wrong before',x,'now',y,'objects with tables',o)
print('## selection'); print(sh('python3',L+'/tools/selchange.py',D,*[a+('='+N[a] if a in N else '') for a in R]))
print('## copies')
def syms(p): return {m.group(1):int(m.group(2)) for m in re.finditer(r'(?m)^(\S+) (\d+)( |$)',sh('python3',L+'/tools/objsym.py',p,'.'))} if os.path.exists(p) else {}
for a in R:
    h=syms('%s/%s.head.obj'%(D,a)); n=syms('%s/%s.new.obj'%(D,a)); k=lambda s:s.startswith(('??1','??0','??_G','??_E','?')) and not s.startswith('??_7') and not s.startswith('??_C')
    g=[s for s in n if s not in h and k(s) and s!=N.get(a)]; l=[s for s in h if s not in n and k(s)]
    if g or l: print(a,'+',[s[:90] for s in g][:14],'-',[s[:90] for s in l][:14])
print('## Leaf / Flags'); cur=None; w={}
for l in open(PF,errors='replace'):
    if l.startswith('+++'): cur=l.strip()[-12:-4] if l.strip().endswith('.cpp') else None
    m=re.match(r'([+-])// (Leaf|Flags):(.*)',l)
    if cur and m: w.setdefault((cur,m[2]),{})[m[1]]=m[3].strip()[:80]
for (a,k),v in w.items(): print(a,k,'new' if '-' not in v else 'gone' if '+' not in v else 'changed',v.get('-',''),'->',v.get('+',''))
