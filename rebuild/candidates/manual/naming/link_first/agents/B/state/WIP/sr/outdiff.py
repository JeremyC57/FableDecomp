#!/usr/bin/env python3
# Use: python3 outdiff.py TREE NEWOBJ_DIR HEADOBJ_DIR WORK_DIR HAND.tsv   (before a build; compiles each landed object that holds a copy once into WORK_DIR; needs LT set as for the lane tools)
# TREE = your own FullDecomp clone at HEAD's text (read only); NEWOBJ_DIR/<addr>.obj, HEADOBJ_DIR/<addr>.obj, HAND.tsv (owner, old, new, target; a row that keeps its name needs its
# line with the name twice) as for strongpre.py. For every kit row whose own name is a pick-any copy in the new object it compares all landed objects outside the kit that define
# the name, and prints the ones whose body differs, with the home's kind at HEAD (strong / any). A's rule: a home that goes strong -> pick-any may only have IDENTICAL copies, referred to or not.
import os,sys,subprocess,re,glob
from concurrent.futures import ThreadPoolExecutor
S='/opt/fable_lane/'; W,NO,HH,OD,HAND=[os.path.abspath(x) for x in sys.argv[1:6]]; os.makedirs(OD,exist_ok=True); LT=os.environ.get('LT','tools/decomp_pipeline/linux_lane/lane_tools'); CMP=W+'/'+LT+'/coordinator/kit/comdat_cmp.py'
PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); FL={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",PS,re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b)); FL[k.get('Address','').lower()]=(k.get('Source',''),[x for x in k.get('CompilerFlags','').split() if x not in ('/O2','/Oy','/W3')])
def sel(o,name):
    if not os.path.exists(o): return None
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; secs={}; cur=num=None; sec=None
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): cur=l[6:]
        elif l.startswith('Section: '):
            num=l.split('(')[-1].rstrip(')')
            if cur==name: sec=num
        elif l.startswith('Selection: '): secs[num]=l[11:]
    return None if sec in (None,'0') else ('any' if 'Any' in secs.get(sec,'') else 'strong')
newest={}
for e in os.scandir(S+'orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in newest or m>newest[a][0]: newest[a]=(m,e.path)
N={}; J=[]
for k in ['kit']:
    H=[l.split('\t') for l in open(HAND).read().split('\n')[1:] if l]; own={h[0] for h in H}
    for h in H:
        if h[0]==h[3] and (k,h[0]) not in N:
            o=NO+'/%s.obj'%h[0]; hs=sel(HH+'/%s.obj'%h[0],h[1]); ns=sel(o,h[2])
            if ns=='any': N[(k,h[0])]=(h[2],hs,o,own)
            elif ns is None: print('?',k,h[0],'new self not in NEWOBJ_DIR',h[2][:80])
names={}
for q,v in N.items(): names.setdefault(v[0],[]).append(q)
for a,(m,p) in newest.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        kk,_,s=l.rstrip('\n').partition('\t')
        if kk!='U' and s in names:
            for q in names[s]:
                if a not in N[q][3]: J.append((q,a,s))
def comp(a):
    o=OD+'/%s.obj'%a
    if not os.path.exists(o): subprocess.run(['nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+FL[a][0],o]+FL[a][1],cwd=W,env=dict(os.environ,FABLE_ROOT=W),capture_output=True) if a in FL else None
A=sorted({j[1] for j in J}); print(len(N),'pick-any selves;',len(J),'copies in',len(A),'landed objects',flush=True)
with ThreadPoolExecutor(3) as ex: list(ex.map(comp,A))
bad={}; n={}
def cmp_(j):
    q,a,s=j; r=subprocess.run(['python3',CMP,s,N[q][2],OD+'/%s.obj'%a,'--norm-anon'],capture_output=True,text=True).stdout; return q,a,r
with ThreadPoolExecutor(3) as ex: R=list(ex.map(cmp_,J))
for q,a,r in R:
    n[q]=n.get(q,0)+1; L=[l for l in r.split('\n') if 'DIFF' in l and not l.startswith(('selection','DIFFERENT'))]
    if L or not r: bad.setdefault(q,[]).append((a,next((re.sub(r'\s+',' ',l)[:26] for l in r.split('\n') if l.startswith('size')),'?')))
for q in sorted(bad): print('DIFF',*q,'home at HEAD',N[q][1],'| %d copies, %d differ:'%(n[q],len(bad[q])),*('%s(%s)'%x for x in sorted(bad[q])),'|',N[q][0][:100])
print('strong at HEAD:',{k:sum(1 for q in N if q[0]==k and N[q][1]=='strong') for k in ['kit']})
