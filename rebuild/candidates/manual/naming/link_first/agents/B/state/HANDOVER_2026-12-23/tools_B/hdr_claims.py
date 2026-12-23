# headers edited by a kit against the newest claim of each header; list lines with commas are read too
import sys,re,glob,os
last={}
for n,l in enumerate(open('<S>/sr/CLAIMS_NOW.tsv',encoding='utf-8',errors='replace'),1):
    f=l.rstrip('\n').split('\t')
    if len(f)<5: continue
    for x in f[2].split(','):
        if x.endswith('.h'): last[x.strip()]=(n,f[1],f[4],(f[5] if len(f)>5 else '')[:90])
seen={}
for p in sys.argv[1:]:
    t=open(p,errors='replace').read()
    k=os.path.basename(os.path.dirname(p))
    for h in set(re.findall(r'(rebuild/include/[\w./]+?\.h)\b',t if not p.endswith('.patch') else '\n'.join(l for l in t.split('\n') if l.startswith('+++')))): seen.setdefault((k,h),0)
for k,h in sorted(seen):
    c=last.get(h)
    if not c or c[1]!='B' or c[2]!='claimed': print(k,h.replace('rebuild/include/',''),c)
print('kits/headers',len(seen))
