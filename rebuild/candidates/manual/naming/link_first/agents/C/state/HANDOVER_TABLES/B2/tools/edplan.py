# edplan.py ROWSFILE OBJDIR: name edits planned by A's editors (HAND.tsv) for rows of a kit, against the built objects
import sys,subprocess,re
W='rebuild/candidates/manual/naming/link_first/agents/A/WIP'
rows=[l[:8].lower() for l in open(sys.argv[1]) if re.match('[0-9a-f]{8}',l)]
fs=[f for f in subprocess.run(['git','ls-tree','-r','--name-only','origin/FullDecomp-C',W],capture_output=True,text=True).stdout.split() if re.search(r'/ED[1-4]/.*(HAND|own_pdb_rows)\.tsv$',f)]
seen=set(); ok=0
O={r:open(sys.argv[2]+'/%s.obj'%r,'rb').read() for r in rows}
for f in fs:
    for l in subprocess.run(['git','show','origin/FullDecomp-C:'+f],capture_output=True).stdout.decode('latin1').split('\n'):
        p=l.split('\t'); a=p[0].lower()[-8:]
        if a not in O: continue
        n=[x for x in p[1:] if re.match(r'[?_]',x)]
        if len(n)<2: continue
        k=(a,n[0],n[1])
        if k in seen: continue
        seen.add(k)
        has=lambda s:(s.encode()+b'\0') in O[a]
        if has(n[1]) and not has(n[0]): ok+=1
        else: print(a,f[len(W)+1:],'OLD',n[0],has(n[0]),'NEW',n[1],has(n[1]))
print('planned name pairs',len(seen),'done as planned',ok)
W4=W+'/ED4/DOUBLE_NAMES/'; c=b=0
for f in subprocess.run(['git','ls-tree','-r','--name-only','origin/FullDecomp-C',W4],capture_output=True,text=True).stdout.split():
    if not f.endswith('.tsv'): continue
    for l in subprocess.run(['git','show','origin/FullDecomp-C:'+f],capture_output=True).stdout.decode('latin1').split('\n')[1:]:
        p=l.split('\t')
        if len(p)<8: continue
        for a in set(re.findall('[0-9a-f]{8}',p[7].lower()))&set(rows):
            c+=1
            if (p[4].encode()+b'\0') in O[a]: b+=1; print(a,'still has',p[4],'| right',p[2],p[0])
print('double names in rows of the kit',c,'still there',b)
