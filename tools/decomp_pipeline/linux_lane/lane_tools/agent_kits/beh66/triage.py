# triage.py: for BEH7's held / not-attempted inline rows: the RTTI chain (rtti_bases.tsv), each vftable slot 1..n's bound spelling
# (landed // Leaf: / self_symbols), classified: OK (a U/M/E virtual of a chain class), STANDIN (anything else bound), NOBIND (unlanded),
# PURE (_purecall). Writes $A/triage.tsv; prints counts.
import os,re,sys
exec(open(os.environ['A']+'/tools/vtdiff.py').read().split('sv={')[0])
W=os.environ['W']
sv={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(os.environ['A']+'/isurvey.tsv')}
held=[l.rstrip('\n').split('\t') for l in open(os.environ['S']+'/w23/agentBEH7/HELD.tsv')][1:]
chain={}
for l in open(W+'/ghidra_out/rtti_bases.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>4: chain[p[1]]=[x.split('@')[0] for x in p[4].split(';')]
pure={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if 'purecall' in q[1]: pure[q[0]]=1
out=[]
for a,c,st,rsn in held:
    r=sv[a]; C=r[2]; ch=[C]+chain.get(C,[]); s=vt(int(r[7],16)); cls=[]
    for k in range(1,len(s)):
        ad='%08x'%s[k]; sp=nm(ad)
        if sp=='UNLANDED': v='NOBIND'
        elif ad in pure or 'purecall' in sp: v='PURE'
        else:
            m=re.match(r'\?(\w+)@(\w+)@@([A-Z])',sp)
            v='OK' if m and m.group(2) in ch and m.group(3) in 'UMEQ' and m.group(3)!='Q' else 'STANDIN'
        cls.append(f'{k}:{v}:{ad}:{sp}')
    bad=[x for x in cls if ':STANDIN:' in x]; nb=[x for x in cls if ':NOBIND:' in x]
    verdict='STANDIN' if bad else ('NOBIND' if nb else 'CLEAN')
    out.append([a,C,st,verdict,'>'.join(ch[:-2]),str(len(s)),' '.join(bad+nb)])
open(os.environ['A']+'/triage.tsv','w').write('\n'.join('\t'.join(x) for x in out)+'\n')
from collections import Counter
print(Counter(x[3] for x in out))
for x in out:
    if x[3]!='STANDIN': print(x[0],x[1][14:],x[3],x[4].replace('CAIStateGroup_',''),x[6][:150])
