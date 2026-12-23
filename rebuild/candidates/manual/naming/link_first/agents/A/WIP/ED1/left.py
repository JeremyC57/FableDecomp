"""left.py : RS5 edits by group: rows of mine that stand in RS5 only / also in other lists / not mine; ready edits; files changed since the snapshot"""
import csv,os,re,subprocess,collections
S=os.environ['S']; mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED1.txt') if l.strip()}
RW={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('rebuild/candidates/manual/naming/link_first/name_risk/research/editors/ROWS.tsv')}
ch={f[-12:-4] for f in subprocess.run(['git','diff','--name-only','ef54e71a97','HEAD','--','rebuild/src'],capture_output=True,text=True).stdout.split()}
done={a for k in ('SHARED_1','DTOR_1') for a in open(os.environ['KEEP']+'/%s/rows.txt'%k).read().split()}
G=collections.OrderedDict()
for r in csv.DictReader(open(S+'/research/RS5/EDITS.tsv'),delimiter='\t',quoting=3):
    m=re.search(r'([0-9a-f]{8})(?:\.cpp)?$',r['file_or_row']); a=m[1] if m else r['file_or_row'][-40:]
    G.setdefault(r['group'],{}).setdefault(a,[]).append(r)
for g,d in G.items():
    c=collections.Counter(); ex=[]
    for a,l in d.items():
        k='done' if a in done else 'not mine' if a not in mine else ('only RS5' if RW.get(a,['']*3)[2]=='RS5' else 'more lists')
        if k in('only RS5','more lists'): k+=' ready' if all(x['ready_file'] for x in l) else ' hand'
        if k.startswith('only') and a in ch: k+=' (changed)'
        c[k]+=1
    print(g,len(d),dict(c))
