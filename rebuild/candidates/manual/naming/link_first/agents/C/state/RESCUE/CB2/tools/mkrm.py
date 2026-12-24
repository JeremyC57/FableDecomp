# mkrm.py KIT "list text" "ordinal" : first text of r/KIT/readme.txt (groups of np.txt by header)
import sys,re,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; K,lst,o=sys.argv[1:4]; R=L+K+'/'
out=set(open(R+'out.txt').read().split()); G={}; U={}
for l in open(R+'np.txt'):
    m=re.match(r'0x(\S+) \| headers (.*?) \| gone (.*?) \| new (.*)',l)
    if not m or m[1].lower() in out: continue
    hs=[h for h in m[2].split(', ') if h not in('-','rebuild_abi.h','fable_compiler.h')]
    if not hs and m[3]=='-': continue
    un=[h for h in hs if '/src/compiled/' in h]
    k=', '.join('`%s`'%h.replace('../','') for h in hs) or "(no header: the row's own model of the PDB class or STLport type)"
    (U if un else G).setdefault(k,[]).append('0x'+m[1])
t='''[title]
rows that take the names of the PDBs and of STLport, and call by them (%s list)
[intro]
Account C link-first kit from the name survey of the landed rows (reader R4, list %s). No function changes: every row's own bytes are Fable.exe's before and after. No shared header is edited.
[more]
**Not a plain rename.** In these rows the row's local class goes; the shared one is included, with opt-ins the header already has, or the row's own model takes the PDB class. The own function was compiled both ways and is the same.

| Rows | Header |
|---|---|
'''%(o,lst)+''.join('| %s | %s |\n'%(', '.join(v),k) for k,v in sorted(G.items(),key=lambda x:x[1][0]))
if U: t+='\nThese rows are emitted by the compiler together with another function (a deleting destructor with the class table, a container base with its container), so each includes the unit that has it:\n\n| Rows | Unit |\n|---|---|\n'+''.join('| %s | %s |\n'%(', '.join(v),k) for k,v in sorted(U.items(),key=lambda x:x[1][0]))
t+='''[open]
OPEN?
[subject]
land: ROWS? rows take their PDB and STLport names and call by them (%s list)
[body]
ROWS? rows from the name survey of the landed rows. OWN? functions get the name of the PDBs, of STLport or, where no source has one, a descriptive name with its basis; the others keep their name and call by better names. No function changes, no shared header changes.
[checks]
CHECKS?
'''%o
open(R+'readme.txt','w').write(t); print(K,len(G),len(U))
