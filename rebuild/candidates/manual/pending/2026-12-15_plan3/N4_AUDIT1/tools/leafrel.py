# leafrel.py <obj> <leaf> : relocations of the leaf's COMDAT section, read straight from COFF (independent of objdump), each tagged D (symbol defined in this object) or U
import sys, struct
sys.path.insert(0, sys.argv[3] + '/tools/decomp_pipeline'); import reloc_identity as R
secs, syms = R.coff_read(sys.argv[1], relocation_types=True)
lf = [s for s in syms.values() if s['name'] == sys.argv[2] and s['sec'] > 0]
if not lf: print('NO_LEAF'); sys.exit()
sec = secs[lf[0]['sec'] - 1]
for off, ti in sorted(sec['relocs'].items()):
    s = syms[ti]; print('%x\t%s\t%s' % (off, 'D' if s['sec'] > 0 else 'U', s['name'][:90]))
