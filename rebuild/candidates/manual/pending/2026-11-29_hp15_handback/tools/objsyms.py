"""objsyms.py <obj...>: defined (D) and undefined (U) external symbols of each object, `?A0x` locals skipped. python3 -I -B."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
for p in sys.argv[1:]:
    syms, secs, raw, relocs = K.coff(p)
    for s in syms.values():
        if s['cls'] == 2 and '?A0x' not in s['name']: print(os.path.basename(p), 'D' if s['sec'] > 0 else 'U', s['name'])
