#!/usr/bin/env python3
"""outside.py KDIR KIT : after a passed pre56: DIFFCOPY_OK.txt (from OUTSIDE_COPIES.txt and the new-self line of the log) into KDIR, and the README's __OUTSIDE__ sentence."""
import sys,re,os
K,N=sys.argv[1:3]; B='LANEROOT/p9_b7/'; os.chdir(os.environ['W']); G=B+'gate2/pre56_%s'%N
log=open(G+'.log').read(); m=re.findall(r'new-self check[^\n]*: (\d+) new selves.*?(\d+) define the self: (\d+) identical pick-any copies, (\d+) T3 pick-any debt, (\d+) pre-existing outside copies listed',log)[-1]; assert 'PRE56_PASS' in log
n,df,same,debt,diff=map(int,m)
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); order={a.lower():i for i,a in enumerate(re.findall(r"\[pscustomobject\]@\{\r?\n\s*Address = '([0-9a-fA-F]{8})'",ps))}
import glob
H={}; bad=[]
for p in sorted(glob.glob(G+'/OUTSIDE_COPIES*.txt')):
    for l in open(p):
        if not l.strip(): continue
        q=re.match(r"OUTSIDE\t0x(\w{8}) .*? v 0x(\w{8}) \(\w+\): (.*?) \[comdat_cmp DIFFERENT from the home; (.*)\]\s*$",l); assert q,l
        h,x,s,t=q.groups(); how=t.split(';')[-1].strip(); state='head' if "own copy at HEAD" in t else ('same' if "the copy is HEAD's" in t else '?'); assert state!='?',l
        H.setdefault((h.lower(),s),[]).append((x.lower(),how,state))
tot=sum(map(len,H.values())); lines=tot
for k in H: H[k]=sorted(set(H[k]))   # a copy is printed once per emitting kit row: every distinct copy once
sys.path.insert(0,os.path.join(os.environ['LT'],'coordinator')); from objeq_rename import coff,N as NN
def size(a,s,dirs):   # bytes of the function s in the object of a
    for d in dirs:
        for o in glob.glob(G+'/'+d+'/**/%s.obj'%a,recursive=True):
            S,Y=coff(o)
            for y in Y.values():
                if (NN(y['name'])==NN(s) or (len(s)>=100 and y['typ']==32 and NN(y['name']).startswith(NN(s)))) and y['sec']>0: return S[y['sec']-1]['size']
    sys.exit('no size of %s in %s'%(s,a))
def nb(x,s): return '%d bytes'%size(x,s,('newself_definers','own_head','lv','sd'))
assert lines==diff,(lines,diff); diff=len({(x,s) for (h,s),L in H.items() for x,_,_ in L})
def kind(how):
    if how.startswith('reached by alias'): return 'Reached only from the class table, through the weak alias ??_E of the same name; no code calls the copy'
    if how.startswith('referenced from data'): return 'Referenced only from data (%s); no code calls the copy'%re.search(r'\((.*?)\)',how)[1]
    return 'Nothing in these objects refers to the copy'
O=['Step 6b (gate log, logs/): %d landed copies of the kit\'s names outside the kit were compiled and compared with their homes; %d are identical%s. The %s in the objects at HEAD already, under exactly these names, and each is identical to HEAD\'s own copy (step 6b); the kit changes none and adds none.'%(df,same,', %d are T3 debt'%debt if debt else '','other one is' if diff==1 else 'other %d are'%diff)]
before=[]
for (h,s),L in sorted(H.items()):
    g={}
    for x,how,st in L: g.setdefault(kind(how),[]).append(x)
    O.append('- home 0x%s %s (%s): '%(h.upper(),s,'%d bytes'%size(h,s,('lv','newself_definers','sd')))+'. '.join(', '.join('0x%s (%s)'%(x.upper(),nb(x,s)) for x in sorted(xs))+'. '+k for k,xs in g.items())+'.')
    before+=[(x,h) for x,_,_ in L]
if before:   # main, 2026-12-23: the order of the objects in our link (rebuild/oracles/link_order.txt), read by order_link.py; not the catalog order
    import subprocess
    r=subprocess.run(['python3',os.environ['LT']+'/coordinator/order_link.py']+['%s:%s'%(h,x) for x,h in sorted(set(before))],capture_output=True,text=True); out=r.stdout.strip()
    if r.returncode: sys.exit('order_link.py: a home stands after a differing copy, or a row is missing:\n'+out+r.stderr[-300:])
    O.append('Link order (order_link.py, rebuild/oracles/link_order.txt): each home stands before every one of these copies.')
if diff: open(K+'/DIFFCOPY_OK.txt','w').write('\n'.join(O)+'\n')
R=K+'/README.md'; r=open(R).read(); assert '__OUTSIDE__' in r
t='Step 6b compares %d landed copies outside the kit: %d are IDENTICAL to their homes'%(df,same)+(('; %d differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).'%diff) if diff else '.')
open(R,'w').write(r.replace('__OUTSIDE__',t)); print(t); print('\n'.join(O)[:1500])
