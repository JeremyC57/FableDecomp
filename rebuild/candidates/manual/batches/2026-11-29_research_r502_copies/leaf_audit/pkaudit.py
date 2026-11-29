import os,re,sys,json
roots=sys.argv[1:]
rec=json.load(open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/r29/hp14trk/a.json'))
bc=open('rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read();src={}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}",bc,re.S):
    d=dict(re.findall(r"(\w+) = '([^']*)'",m.group(1)))
    if 'Address' in d and d.get('Source'): src[d['Address'].lower().replace('0x','')]='rebuild/src/compiled/'+d['Source']
seen={}
for r in roots:
    for dp,dn,fn in os.walk(r):
        for f in fn:
            if not f.endswith('.tsv'): continue
            m=re.search(r'([0-9a-f]{8})',f)
            if not m: continue
            p=os.path.join(dp,f)
            try: h=open(p,errors='replace').readline()
            except: continue
            if not h.startswith('# leaf'): continue
            a=m.group(1); leaf=h.split()[2] if len(h.split())>2 else ''
            t=open(src[a],errors='replace').read() if a in src else ''
            lm=re.search(r"^//\s*Leaf:\s*(\S+)",t,re.M); L=lm.group(1) if lm else ''
            selfs={L, rec.get(a,{}).get('self_leaf','')}
            ok = leaf in selfs
            if not ok: seen.setdefault(a,[]).append((p,leaf,L))
for a,v in sorted(seen.items()):
    for p,leaf,L in v[:1]: print(a, len(v), 'pkleaf', leaf[:60], 'rowleaf', L[:60], p.replace('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad','$S'))
print('rows with a mismatched pk leaf:',len(seen),file=sys.stderr)
