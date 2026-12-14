# marks_unit.py <stage eventunit63> : the two text edits made on Codex's 26 unit sources: a `// Descriptive:` line on each row, and the owner comment.
import sys,glob
st=sys.argv[1]; D='// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.'
for p in sorted(glob.glob(st+'/rebuild/src/compiled/00/c2/*.cpp')):
    s=open(p,encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in s else '\n'; L=s.split(nl)
    i=[k for k,l in enumerate(L) if l.startswith('// Leaf:')][0]
    if not any(l.startswith('// Descriptive') for l in L):
        j=max(i,max([k for k,l in enumerate(L[:6]) if l.startswith('// Flags:')] or [i])); L.insert(j+1,D)
    s=nl.join(L)
    old='// Option S proposal. The methods follow address order in one CSoundEvent unit.'
    if old in s:
        s=s.replace(old,('// Option S owner: 26 CSoundEvent methods of one libpk translation unit, in retail address order (0x00C20720 CheckState .. 0x00C21A50 Update).\n'
                         '// libpk has no PDB; membership rests on the retail image (owner ruling 2026-12-14): the bytes match as one unit, no call in the window\n'
                         '// 0x00C20720..0x00C21D30 goes forward, and the class vftable 0x012B3674 is stored by the in-window constructor and destructor.').replace('\n',nl))
    open(p,'w',encoding='utf-8',newline='').write(s)
