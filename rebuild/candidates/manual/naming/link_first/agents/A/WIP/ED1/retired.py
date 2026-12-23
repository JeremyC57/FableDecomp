"""retired.py KIT : every name the kit retires (RENAMED + deleted table lines + HEAD self names), searched (1) as identifier in all landed sources and shared headers, (2) as symbol in the orphan cache (newest entry per row). Rows of the kit are left out."""
import os,re,sys,collections,subprocess
K=os.environ['KITS']+'/'+sys.argv[1]; rows=set(open(K+'/rows.txt').read().split()); old=set(); TREES=set()
for l in open(K+'/TABLE_CHANGES.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if q[0] in('delete','replace'): old.add(q[1].split(' -> ')[0])
for l in open(K+'/RENAME.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>1: old.add(q[0])
ids={m for s in old for m in re.findall(r'CRetailTree_erase[0-9a-f]{8}|\w+_[0-9a-f]{8}',s)}
print(len(old),'retired symbols;',len(ids),'identifiers with an address')
for i in sorted(ids):
    r=subprocess.run(['grep','-rlw',i,'rebuild/src/compiled','rebuild/include'],capture_output=True,text=True).stdout.split(); r=[x for x in r if x[-12:-4] not in rows]
    if r:
        for x in r:
            code=[n for n,l in enumerate(open(x,errors='replace'),1) if re.search(r'\b%s\b'%i,l.split('//')[0])]
            print('SOURCE',i,x[-70:],'code lines %s'%code[:5] if code else 'comment only')
D=os.environ['S']+'/orphan_cache/'; new={}
with os.scandir(D) as it:
    for e in it:
        if e.name.endswith('.tsv'):
            a=e.name[:8]; m=e.stat().st_mtime
            if a not in new or m>new[a][0]: new[a]=(m,e.path)
n=0
for a,(m,p) in new.items():
    if a in rows: continue
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[1] in old: print('OBJECT',a,q[0],q[1][:150]); n+=1
print('objects outside the kit with a retired symbol:',n)
