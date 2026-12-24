"""movtab.py KIT DRAFT: puts KIT.why.tsv (movfix.py) as a table at MOVESTABLE of the draft"""
import sys,collections,re,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K,D=sys.argv[1:3]; p=L+K+'.why.tsv'; t=open(D).read(); assert 'MOVESTABLE' in t
if not os.path.exists(p): r='No line had to be corrected.'
else:
    C={'D':'the new name stands in no PDB; it has a line in `DESCRIPTIVE.tsv` or in the registry','S':'one spelling is left, an STLport or compiler-generated name','P':'one spelling is left, a PDB name','F':'the own name is a PDB name; a caller outside the kit still has an old name: '}
    g=collections.OrderedDict()
    for l in open(p).read().splitlines()[1:]:
        a,w,o,n,left=l.split('\t'); f=''
        if w=='F': f=', '.join('0x'+x.upper() for x in sorted(set(re.findall(r'\b([0-9a-f]{8})\b',left))-{a}))
        g.setdefault((w,o,n,f),[]).append('0x'+a.upper())
    r='| Rows | Predicted | Now | Cause |\n|---|---|---|---|\n'+'\n'.join(f"| {' '.join(v)} | {o} | {n} | {C[w]}{f} |" for (w,o,n,f),v in g.items())
open(D,'w').write(t.replace('MOVESTABLE',r)); print(r[:900])
