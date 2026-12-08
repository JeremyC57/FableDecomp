# pdbsrc.py <symbol>: "Ego_r.pdb 0x.. + FableWin.pdb 0x.." / "FableWin.pdb only (one PDB, used as proven; 0x..)" / Ego_d
import sys,os
W=os.environ['W']; s=sys.argv[1]; r={}
for f,k in (('egor_pdb_names.tsv','Ego_r.pdb'),('fablewin_pdb_names.tsv','FableWin.pdb')):
    for l in open(f'{W}/ghidra_out/{f}',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[1]==s: r.setdefault(k,q[0].replace('0x','').upper().zfill(8))
d=any(l.split('\t')[0]==s for l in open(f'{W}/ghidra_out/egod_carved_names.tsv',errors='replace'))
if len(r)==2: print(f"Ego_r.pdb 0x{r['Ego_r.pdb']} + FableWin.pdb 0x{r['FableWin.pdb']}"+(' (+ Ego_d)' if d else ''))
elif r: k=list(r)[0]; print(f"{k} only (one PDB, used as proven; 0x{r[k]})"+(' + Ego_d carved' if d else ''))
elif d: print('Ego_d carved only (one PDB, used as proven)')
else: print('NONE')
