#!/usr/bin/env python3
"""usage: precheck_7b.py PF_FOLDER [KIT_FOLDER]   (PF_FOLDER holds lv/ and own_head/ of a pre-check or gate run; reads only; exit 1 when a clash is gained)

Finds before the gate what step 7b (owner link) stops on: a symbol that one row object defines as a strong COMDAT (or in a plain section) and
another object defines too. Compared with the same rows' HEAD objects in own_head/: `GAINED` lines are new clashes or new definers, `kept` lines
are at HEAD too. KIT_FOLDER/OPTION_S.tsv (thin, parent) joins include rows with their unit, one object per unit, as the gate does.
Not covered: definers outside the kit (the gate links those too), and the gate's own excuses (LINK_excused.txt), so the gate decides."""
import collections, glob, os, struct, sys

def defs(path):
    """external symbols the object defines, with the COMDAT selection of their section (0 = no COMDAT)"""
    d = open(path, 'rb').read(); ptr, n = struct.unpack_from('<II', d, 8); strings = d[ptr + 18 * n:]; i = 0; sel = {}
    while i < n:
        r = d[ptr + 18 * i:ptr + 18 * i + 18]; value, sec, typ, cls, aux = struct.unpack('<IhHBB', r[8:])
        name = strings[struct.unpack('<I', r[4:8])[0]:].split(b'\0')[0] if r[:4] == b'\0' * 4 else r[:8].rstrip(b'\0')
        if cls == 3 and aux and sec > 0 and sec not in sel: sel[sec] = d[ptr + 18 * (i + 1) + 14]
        if cls == 2 and sec > 0: yield name.decode('latin1'), sel.get(sec, 0)
        i += 1 + aux

def clashes(files):
    found = collections.defaultdict(dict)
    for f in files:
        for name, s in defs(f): found[name][os.path.basename(f)[:8]] = s
    return {name: x for name, x in found.items() if len(x) > 1 and any(s in (0, 1) for s in x.values())}

def main():
    if len(sys.argv) not in (2, 3): sys.exit(__doc__.split('\n')[0])
    pf = sys.argv[1]; opt = os.path.join(sys.argv[2], 'OPTION_S.tsv') if len(sys.argv) == 3 else ''
    parent = dict(l.split('\t')[:2] for l in open(opt).read().splitlines()[1:] if l.strip()) if opt and os.path.exists(opt) else {}
    def one_per_unit(files):
        by = {os.path.basename(f)[:8]: f for f in files if len(os.path.basename(f)) == 12}; seen = set(); out = []
        for a in sorted(by, key=lambda a: (a not in parent.values(), a)):
            unit = parent.get(a, a)
            if unit not in seen: seen.add(unit); out.append(by[a])
        return out
    new = one_per_unit(glob.glob(pf + '/lv/**/*.obj', recursive=True)); head = one_per_unit(glob.glob(pf + '/own_head/*.obj'))
    if not new or not head: sys.exit('precheck_7b: no objects under %s/lv or %s/own_head (a finished gate deletes own_head)' % (pf, pf))
    a, b = clashes(new), clashes(head); unit = lambda x: {parent.get(k, k) for k in x}
    gained = [s for s in a if s not in b or unit(a[s]) - unit(b[s])]
    for s in sorted(a): print('GAINED' if s in gained else 'kept', s, ' '.join('%s:%s' % (k, 'strong' if v in (0, 1) else 'pickany') for k, v in sorted(a[s].items())))
    print('precheck_7b: %d new and %d HEAD objects, %d clashes, %d gained' % (len(new), len(head), len(a), len(gained))); sys.exit(1 if gained else 0)
main()
