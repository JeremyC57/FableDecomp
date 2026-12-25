import re,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'
base={}
for l in open('ghidra_out/rtti_bases.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t'); m=re.findall(r'\.\?A[VU]([^\s,;:]+?)@@',l)
    if m: base[m[0]]=m[1:]
taken=set(open(L+'/tt/taken.txt').read().split()); T=collections.defaultdict(set); C=collections.defaultdict(set); G={}
for l in open(S+'/research/sweep/GROUPS2.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[1]!='CB4' or p[2] not in('OTHER','AISTATE'): continue
    n=re.sub(r'^\?\?_7(.*?)@@6B.*',r'\1',p[6]); n=n.split('@@')[0]; b=base.get(n,[])
    root=next((x for x in reversed(b) if x not in('CBaseObject','CBaseClassNonCopyable','CIVCountedPointeeBase','CBaseNonCopyable')),n)
    if n.startswith('?$'): root=re.match(r'\?\$(\w+)',n)[1]+'<>'
    rs=set(p[9].split(','))-taken
    if rs: T[p[2]+' '+root]|=rs; C[p[2]+' '+root].add(n)
for k,v in sorted(T.items(),key=lambda x:-len(x[1])): print(len(v),k,len(C[k]),'classes:',' '.join(sorted(C[k]))[:160])
