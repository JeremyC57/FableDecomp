# nameclaims.py KIT: every own name of the kit's sources against the three PDB name sets, beside what the README table and DESCRIPTIVE.tsv say
import re,glob,sys,os
S='/tmp/claude-0/s/912842151751/scratchpad'; K=S+'/codex_review/kits/'+sys.argv[1]+'/'
P={}; norm=lambda n: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
for f in('egor','fablewin'):
    for l in open(f'ghidra_out/{f}_pdb_names.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: P.setdefault(norm(q[1]),set()).add(f)
for l in open('ghidra_out/egod_carved_names.tsv'): P.setdefault(norm(l.split('\t')[0]),set()).add('egod')
desc=open(K+'DESCRIPTIVE.tsv').read() if os.path.exists(K+'DESCRIPTIVE.tsv') else ''
rd=open(K+'README.md').read(); n=0
for f in sorted(glob.glob(K+'stage/rebuild/src/compiled/*/*/*.cpp')):
    a=f[-12:-4]; m=re.search(r'^// Leaf: *(\S+)',open(f,errors='replace').read(),re.M); L=m.group(1) if m else None
    s=sorted(P.get(norm(L or ''),())); n+=1
    row=[l for l in rd.splitlines() if l.startswith('| 0x%s |'%a.upper())]
    c=next((l.rstrip(' |').split('|')[-1].strip() for l in row if 'pdb' in l.split('|')[-2].lower() or 'descriptive' in l or 'DESCRIPTIVE' in l),None)
    if c is None: continue
    if 'descriptive' in c.lower() or 'no PDB' in c:
        if s: print('IN A PDB',a,L,s)
        if a not in desc: print('NO DESCRIPTIVE LINE',a,L)
    else:
        want=c.count('.pdb')
        if len([x for x in s if x!='egod'])!=want: print('CLAIM DIFFERS',a,L,s,'|',c)
print('rows',n)
