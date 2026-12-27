import collections,re,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; I=S+'/lanes/CB2/r/C_IPFAM/'
G=[l.rstrip('\n').split('\t') for l in open(S+'/research/sweep/GROUPS2.tsv')][1:]
fam={q[0]:q for q in (l.rstrip('\n').split('\t') for l in open(I+'rows.tsv')) if re.match('[0-9a-f]{8}$',q[0])}
rt=collections.defaultdict(set)
for q in G:
    for r in q[9].split(','): rt[r].add((q[1],q[2],q[6]))
ip=set(r for r in rt if any(b=='CB2' and g=='IPTR' for b,g,_ in rt[r]))
act=set(r for r in rt if any(b=='CB2' and g=='ACTION' for b,g,_ in rt[r]))
fl=subprocess.check_output(['git','ls-files','rebuild/src/compiled'],cwd=S+'/wt_cb2_g').decode().split()
F={f[-12:-4]:os.path.basename(f)[:-13] for f in fl}; P={f[-12:-4]:f for f in fl}
def cls(r):
    t=open(S+'/wt_cb2_g/'+P[r],errors='replace').read(); m=re.search(r'(?m)^//\s*Leaf:\s*(\S+)',t); s=None
    if m and m[1].startswith('?'):
        m2=re.match(r'\?\?(?:[0-9]|_[A-Z])(\w+)@|\?\w+@(\w+)@',m[1]); s=m2 and (m2[1] or m2[2])
    return s or re.split('_',F[r])[0]
def grp(r):
    c=cls(r); f=F[r]; g=[g for b,g,_ in rt[r] if b=='CB4' or b=='CB3' or b=='CB1']
    if r in act or re.match('CCreatureAction|CCombatAction',c+f) or 'CreatureAction' in f or 'CombatAction' in f: return 'ACTION'
    if 'AIStateGroup' in c+f: return 'AISTATE'
    if re.match('CTC',c) or re.match('CTC',f): return 'CTC'
    return 'REST'
out=collections.defaultdict(list)
for r in sorted(set(fam)|ip): out[grp(r)].append(r)
for k in out: print(k,len(out[k]),'made-up',len([r for r in out[k] if r in fam]),'list',len([r for r in out[k] if r in ip]),'also other builder',collections.Counter(b+':'+g for r in out[k] for b,g,_ in rt[r] if b!='CB2'))
print('REST',[(r,cls(r)) for r in out['REST']])
open(I+'cut.tsv','w').write(''.join('%s\t%s\t%s\t%s\t%s\n'%(k,r,cls(r),'made-up' if r in fam else '',' '.join(sorted(set(b+':'+g for b,g,_ in rt[r])))) for k in out for r in out[k]))
