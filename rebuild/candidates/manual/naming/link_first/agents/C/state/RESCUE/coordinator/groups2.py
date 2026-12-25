import csv,re,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'
D='rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/'
T=list(csv.DictReader(open(D+'ALL_FAULTY.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE))
def grp(n,t):
    a=int(t,16)
    if 0x012b1a00<=a<0x012c0000: return 'LIBPK'
    if '@NScript' in n or 'CSpawnedFunc' in n: return 'SCRIPT'
    if 'NCreatureMode' in n: return 'MODE'
    if 'NUISystem' in n or 'NPlayerGui' in n: return 'UI'
    if n.startswith('??_7CTC'): return 'CTC'
    if 'CCreatureAction' in n: return 'ACTION'
    if 'IntelligentPointer' in n or 'CCreaturePointer' in n: return 'IPTR'
    if 'AIState' in n: return 'AISTATE'
    if 'Def@' in n: return 'DEF'
    return 'OTHER'
B={'CTC':'CB3','SCRIPT':'CB3','DEF':'CB4','OTHER':'CB4','MODE':'CB2','IPTR':'CB2','ACTION':'CB2','AISTATE':'CB4','UI':'CB1','LIBPK':'CB1'}
pr=lambda t:'1' if t['class']=='A' and 'slot' in t['fault'] else '2' if t['class']=='A' else '3'
LEN={l.split('\t')[0]:l.split('\t')[3] for l in open(S+'research/VT_LENGTHS.tsv')}
drop=[]
for t in T:
    if t['table'] in LEN:
        t['slots_fable_exe']=LEN[t['table']]; ours=set(re.findall(r'\d+',t['slots_ours']))
        if ours=={LEN[t['table']]}:
            t['fault']=re.sub(r'\+?length','',t['fault']) if 'slots' in t['fault'] else ''
        if not t['fault']: drop.append(t)
print('no fault with the right length:',len(drop),[t['table'] for t in drop],'rows',len(set(x for t in drop for x in re.findall(r'00[0-9a-f]{6}',t['wrong_rows'] or ''))))
T=[t for t in T if t not in drop]
T.sort(key=lambda t:(pr(t),grp(t['name'],t['table']),-int(t['rows_wrong'])))
o=open(S+'research/sweep/GROUPS2.tsv','w'); o.write('order\tbuilder\tgroup\tclass\tfault\ttable\tname\tslots_exe\tslots_ours\twrong_rows\n')
n=collections.defaultdict(lambda:[0,set()]); rows=set()
for t in T:
    g=grp(t['name'],t['table']); w=set(re.findall(r'00[0-9a-f]{6}',t['wrong_rows'] or '')); rows|=w
    o.write('\t'.join([pr(t),B[g],g,t['class'],t['fault'],t['table'],t['name'],t['slots_fable_exe'],t['slots_ours'],','.join(sorted(w))])+'\n')
    k=n[(pr(t),B[g])]; k[0]+=1; k[1]|=w
for k,v in sorted(n.items()): print(k,'tables',v[0],'rows',len(v[1]))
last={}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)<6: continue
    for a in rows&set(re.split(r'[,; ]+',p[2])): last[a]=(p[1],p[4])
print(len(T),len(rows),collections.Counter(last.get(a,('-','')) for a in rows))
A=collections.OrderedDict()
for t in csv.DictReader(open(D+'ADDED_BASES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    A.setdefault(t['table'],[t['name'],t['slots_fable_exe'],set(),set(),set()]); a=A[t['table']]; a[2].add(t['row']); a[3]|=set(t['fault'].split(',')); a[4].add(t['slots_ours'])
for k,a in A.items():
    g=grp(a[0],k); o.write('\t'.join(['4',B[g],g,'added','+'.join(sorted(a[3])),k,a[0],a[1],','.join(sorted(a[4])),','.join(sorted(a[2]))])+'\n'); print('4',B[g],g,k,a[0],len(a[2]))
o.close(); R2=set().union(*(a[2] for a in A.values())); print('added tables',len(A),'rows',len(R2),'new rows',len(R2-rows))
last={}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)<6: continue
    for a in R2&set(re.split(r'[,; ]+',p[2])): last[a]=(p[1],p[4])
print(collections.Counter(last.get(a,('-','')) for a in R2),[a for a in R2 if last.get(a,('-',))[0]!='C'][:20])
