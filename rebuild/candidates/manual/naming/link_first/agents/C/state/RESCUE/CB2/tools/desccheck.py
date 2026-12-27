#!/usr/bin/env python3
# desccheck.py KIT.. (cwd a tree, env L): rows of r/KIT/new_names.tsv whose line in descriptive_names.tsv spells another name and that extra/KIT/DESCRIPTIVE.tsv does not handle (gate: self_multi_check stops)
import os,sys
L=os.environ['L']; D={}
for l in open('rebuild/oracles/descriptive_names.tsv',encoding='utf-8',errors='replace'):
    f=l.rstrip('\n').split('\t')
    if len(f)>1: D.setdefault(f[0].lower().replace('0x',''),[]).append(f[1])
for k in sys.argv[1:]:
    p=f'{L}/extra/{k}/DESCRIPTIVE.tsv'; E=(open(p).read().lower() if os.path.exists(p) else '').replace('0x',''); n=0
    q=f'{L}/r/{k}/new_names.tsv'
    if not os.path.exists(q): print('DESC',k,'STOP no new_names.tsv: tools/newnames.py writes it, empty for a kit without a rename'); continue   # main, 2026-12-27: a missing input never passes
    for l in open(q):
        f=l.rstrip('\n').split('\t')
        if len(f)<2 or not f[1]: print('DESC',k,'EMPTY NAME',l.strip()); n+=1; continue
        for o in D.get(f[0].lower(),[]):
            if o==f[1]: print('same',k,f[0],o[:110])
            elif f'delete\t{f[0].lower()}' not in E and f'replace\t{f[0].lower()}' not in E: print('OPEN',k,f[0],o[:90],'->',f[1][:110]); n+=1
    print('DESC',k,'open',n)
