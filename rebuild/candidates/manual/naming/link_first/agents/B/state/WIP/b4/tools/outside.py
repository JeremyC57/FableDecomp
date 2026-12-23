#!/usr/bin/env python3
"""outside.py KDIR KIT : (B7's tool for this lane) after sd.sh: DIFFCOPY_OK.txt (from OUTSIDE_COPIES.txt and the new-self line of the log) into KDIR, and the README's __OUTSIDE__ sentence."""
import sys,re,os
K,N=sys.argv[1:3]; S=os.environ['S']; os.chdir(os.environ['W']); G=S+'/p9_b4/pf/%s/sdo'%N; KD=S+'/codex_review/kits/'+N
log=open(G+'/sd.log').read(); m=re.findall(r'new-self check[^\n]*: (\d+) new selves.*?(\d+) define the self: (\d+) identical pick-any copies, (\d+) T3 pick-any debt, (\d+) pre-existing outside copies listed',log)[-1]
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
hand=KD+'/DIFFCOPY_OK.txt'
if os.path.exists(hand):   # written by hand: it must name every differing copy
    t=open(hand).read().upper(); miss=[x for L in H.values() for x,_,_ in L if x.upper() not in t]; print('DIFFCOPY_OK by hand,',sum(map(len,H.values())),'differing copies, not named:',miss or '-'); sys.exit(bool(miss))
tot=sum(map(len,H.values())); assert tot==diff,(tot,diff)
def kind(how):
    if how.startswith('reached by alias'): return 'Reached only from the class table, through the weak alias ??_E of the same name; no code calls the copy'
    if how.startswith('referenced from data'): return 'Referenced only from data (%s); no code calls the copy'%re.search(r'\((.*?)\)',how)[1]
    return 'Nothing in these objects refers to the copy'
O=['Step 6b (gate log, logs/): %d landed copies of the kit\'s names outside the kit were compiled and compared with their homes; %d are identical%s. The %s in their objects at HEAD already, under exactly these names, and each is identical to HEAD\'s own copy (step 6b); the kit changes none and adds none.'%(df,same,', %d are T3 debt'%debt if debt else '','other one is' if diff==1 else 'other %d are'%diff)]
before=[]
for (h,s),L in sorted(H.items()):
    g={}
    for x,how,st in L: g.setdefault(kind(how),[]).append(x)
    O.append('- home 0x%s %s (catalog position %d): '%(h.upper(),s,order[h])+'. '.join(', '.join('0x%s (%d)'%(x.upper(),order[x]) for x in sorted(xs))+'. '+k for k,xs in g.items())+'.')
    before+=[(x,h) for x,_,_ in L if order[x]<order[h]]
if before: O.append("Link order: these copies stand before their home in catalog order: "+', '.join('0x%s before 0x%s'%(x.upper(),h.upper()) for x,h in before)+". A link without A's cut of copies that are not the home's would keep them; with the cut the home's body stays. Every other home comes first.")
else: O.append('Link order: every home comes before these copies in catalog order.')
if diff: open(KD+'/DIFFCOPY_OK.txt','w').write('\n'.join(O)+'\n')
print('outside copies: %d compared, %d identical, %d differ'%(df,same,diff))
R=KD+'/README.md'; t=open(R).read()   # the numbers for the README, before the gate
if '__NOUTSIDE__' in t: open(R,'w').write(t.replace('__NOUTSIDE__','Step 6b compiled and compared %d copies of the new names (kit rows and others) with their homes: %d identical, %d different'%(df,same,diff)))
