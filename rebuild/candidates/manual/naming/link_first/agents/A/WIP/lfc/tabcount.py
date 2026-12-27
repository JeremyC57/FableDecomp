import csv,subprocess,re,collections
F='rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/ALL_FAULTY.tsv'
base='17bd819faf'
ch=set()
for l in subprocess.run(['git','diff','--name-only','--no-renames',base,'HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',l)
    if m: ch.add(m.group(1))
R=list(csv.DictReader(open(F,encoding='utf-8',errors='replace'),delimiter='\t')); print(len(R),list(R[0])[:12])
c=collections.Counter(); left=set()
for r in R:
    rows=set(re.findall(r'\b[0-9a-f]{8}\b',r['wrong_rows'])); assert rows,r['table']
    d=rows&ch; c['done' if d==rows else 'part' if d else 'untouched']+=1; left|=rows-ch
print(c,'rows left',len(left))
