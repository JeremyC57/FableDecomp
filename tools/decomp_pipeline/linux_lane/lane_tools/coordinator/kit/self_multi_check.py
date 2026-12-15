#!/usr/bin/env python3
"""self_multi_check.py (tools02i, CENSUS_LINK follow-on 2): two one-name-one-address checks of land_check.sh step 3c, after the kit's
tables are applied.

  self_multi_check.py HEAD_SELF NEW_SELF NEW_DESCRIPTIVE [OK.tsv]

A. self_symbols one name, one address. A symbol spelt by the self lines of two or more addresses is a naming conflict (the census found
   1,032 such symbols at HEAD 2026-12-15, CENSUS_LINK). The check is a baseline: the HEAD set is accepted, and the run stops when a
   symbol gains an address it did not have at HEAD (a new conflict, or an old one widened). OK.tsv (the kit's SELF_MULTI_OK.tsv:
   symbol address reason) excuses one (symbol, address) pair with a reason.
B. descriptive_names follows the respell. For every address whose self lines the kit added or changed, a descriptive_names line that
   spells anything but the new self (the old spelling) stops the run: the kit must delete or replace it (V01: 0x004C6FB0 kept
   `??0CMessageBase@@QAE@XZ` after the class took its PDB name; its self line was an add, so a HEAD-self comparison misses it).
Prints the counts; exit 1 on a stop."""
import sys, collections

def selfs(p):
    m = collections.defaultdict(set); by = {}
    for l in open(p, encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[1]: m[q[1]].add(q[0].lower()); by.setdefault(q[0].lower(), set()).add(q[1])
    return m, by

def main(a):
    hm, hb = selfs(a[0]); nm, nb = selfs(a[1]); ok = set()
    if len(a) > 3:
        try:
            for l in open(a[3]).read().splitlines()[1:]:
                q = l.split('\t')
                if len(q) >= 3 and q[2].strip(): ok.add((q[0], q[1].lower()))
        except FileNotFoundError: pass
    hmulti = {s for s, v in hm.items() if len(v) > 1}; nmulti = {s for s, v in nm.items() if len(v) > 1}; bad = []
    for s in sorted(nmulti):
        gained = sorted(x for x in nm[s] - hm.get(s, set()) if (s, x) not in ok)
        if gained: bad.append('A %s: spelt at %s now (HEAD %s); gained %s' % (s[:90], ','.join(sorted(nm[s])), ','.join(sorted(hm.get(s, ()))) or '-', ','.join(gained)))
    print('self_symbols symbols at 2+ addresses: HEAD %d, now %d; widened or new %d' % (len(hmulti), len(nmulti), len(bad)))
    changed = {x for x in nb if nb[x] != hb.get(x, set())}   # self lines the kit added or replaced
    nd = 0
    for l in open(a[2], encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[0].lower() in changed and q[1] not in nb[q[0].lower()]:
            bad.append('B %s: descriptive_names still spells %s, not the self %s: delete or replace it in DESCRIPTIVE.tsv' % (q[0], q[1][:80], ','.join(sorted(nb[q[0].lower()]))[:80])); nd += 1
    print('respelt selves %d; descriptive lines left on an old spelling %d' % (len(changed), nd))
    for b in bad[:40]: print(b)
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
