# pooltri2.py: per CAIStateGroup pool row, vftable slots whose bound spelling is not a U/M virtual of a class in the RTTI chain (triage.py rule) or unlanded
import os,re
exec(open(os.environ['A']+'/tools/vtdiff.py').read().split('sv={')[0])
sv={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(os.environ['A']+'/isurvey.tsv')}
chain={}
for l in open(W+'/ghidra_out/rtti_bases.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>4: chain[p[1]]=[x.split('@')[0] for x in p[4].split(';')]
done=set(os.environ.get('DONE','').split())
for l in open(os.environ['S']+'/w23/beh_unlanded.tsv'):
    a,ln,c=l.rstrip('\n').split('\t')[:3]
    if a not in sv or a in done: continue
    r=sv[a]; C=r[2]; ch=[C]+chain.get(C,[]); s=vt(int(r[7],16)); bad=[]
    for k in range(1,len(s)):
        ad='%08x'%s[k]; sp=nm(ad)
        if sp=='UNLANDED': bad.append(f'{k}:{ad}:UNLANDED'); continue
        if 'purecall' in sp: continue
        m=re.match(r'\?(\w+)@(\w+)@@([A-Z])',sp)
        if not (m and m.group(2) in ch and m.group(3) in 'UM'): bad.append(f'{k}:{ad}:{sp[:70]}')
    print(a,c,'base='+(ch[1] if len(ch)>1 else ''),len(bad),' | '.join(bad))
