"""vtread.py <obj> <table symbol> <class>: HP11. vtproof's reader alone: the table's slots from its relocations ((offset - value) / 4),
each compared with the retail primary vftable of <class> as vtproof does (names only; EQ / DIFF / PURE / PDB2 / DTOR / NOT_EMITTED).
python3 -I -B, repo root."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K, vtlib as V
obj, tn, cls = sys.argv[1:4]; syms, secs, raw, relocs = K.coff(obj); va, sl = V.primary(cls)
t = None
for s in syms.values():
    if s['name'] == tn and s['sec'] > 0:
        t = {(off - s['val']) // 4: n for off, n, ty in sorted(relocs(s['sec'])) if off >= s['val']}
if t is None: print('NOT_EMITTED'); sys.exit()
for j in range(max(len(sl), len(t))):
    f = sl.get(j, '-'); got = t.get(j, '-'); exp = '__purecall' if f == '00bfea08' else V.NAME.get(f, '')
    v = 'DTOR' if j == 0 and got[:4] in ('??_E', '??_G') else ('EQ' if exp and got == exp else ('PDB2' if (not exp and V.in_pdb(got)) else 'DIFF'))
    print(j, f, v, got)
