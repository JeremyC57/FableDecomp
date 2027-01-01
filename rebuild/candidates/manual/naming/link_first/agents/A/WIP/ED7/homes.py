"""homes.py GROUP : RS4 home rows of ED2 with their differing copies (COPIES_CAUSES) and what is shown for each (COVERAGE): ELIGIBLE when every differing copy is 'same' and shown:
a = every block ran and it is no container/tree function; c = same source text, other flags or pragmas; T = tree/map/set/vector function that still needs its control; N = a block never ran."""
import csv,os,re,sys,collections
S=os.environ['S'];R=S+'/research/RS4/'
mine={l.split()[0] for l in open(S+'/p7_inflight/ED2.txt') if l.strip()}
rd=lambda f:list(csv.DictReader(open(R+f),delimiter='\t',quoting=3))
cov={(r['retail_address'],r['row_with_the_copy'],r['function']):r for r in rd('COVERAGE.tsv')}
cc=collections.defaultdict(list)
for r in rd('COPIES_CAUSES.tsv'): cc[r['retail_address']].append(r)
def kind(r):
    if r['behaviour']!='same': return 'X'
    if 'flags or pragmas' in r['cause'] and 'same text' in r['cause']: return 'c'
    v=cov.get((r['retail_address'],r['row_with_the_copy'],r['function']))
    if not v or v['all_blocks_run']!='yes': return 'N'
    if re.search(r'_Rb_tree|@\?\$(map|set|multimap|multiset|vector|list|deque|hash)|insert|find|lower_bound',r['function']): return 'T'
    return 'a'
if __name__=='__main__':
    n=collections.Counter()
    for l in open(R+'EDITS.tsv'):
        e=l.rstrip('\n').split('\t')
        if e[0]!=sys.argv[1]: continue
        a=re.search(r'_([0-9a-f]{8})\.cpp',e[2]).group(1)
        k=collections.Counter(kind(r) for r in cc[a]); ok=not(set(k)&set('XNT')); n['mine' if a in mine else 'other',ok]+=1
        u=collections.Counter(r['used_in_the_object'] for r in cc[a]); m=re.search(r'\?\S+',e[3])
        print('OK ' if ok else 'NO ','mine ' if a in mine else 'OTHER',a,dict(k),dict(u),(m.group(0) if m else e[3])[:90],sep='\t')
    print(dict(n))
