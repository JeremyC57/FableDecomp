#!/usr/bin/env python3
"""lnk_gained.py NEW_LOG HEAD_LOG [OPTION_S.tsv [EXCUSED_SYMBOLS.txt]] : (tools02f, S2_SUBDEF-4; kit/land_check.sh steps 7 and 7b) what a link gained over its
baseline in LNK2005 terms. Prints one line per LNK2005 symbol of NEW_LOG that HEAD_LOG lacks (the symbol), and, for a symbol both logs
list, one line per definer object NEW_LOG names for it that HEAD_LOG does not (`symbol<TAB>+object`). A link that adds a copy to a clash the
baseline already had is a gain too: comparing symbols alone read "0 gained" there (S2_SUBDEF on GetSubDef<CMazeBattleDef> and
GetSubDef<CTavernGameCoinBaseDef>). An LNK2005 line names two objects, the one reporting and the one `already defined in`; both are
definers. Objects are compared by basename, lowercase, and an Option S thin row's object counts as its parent's (OPTION_S.tsv thin parent),
so link sets that hold one object per unit compare with baselines that held each row's own object.
EXCUSED_SYMBOLS.txt (step 6b's NEXTFIX_SYMBOLS.txt): symbols whose gained definers are identical copies of a NODUPLICATES home whose
selection fix is the kit's next (EXTRA_RULES, S2_SUBDEF-4); their lines go to stderr as `excused` and are not counted."""
import os, re, sys
R = re.compile(r'^(?:.*[\\/])?([^\\/ ]+?)\.obj : error LNK2005: .*\(([^()\s]+)\) already defined in (?:.*[\\/])?([^\\/ ]+?)\.obj')
par = {}
if len(sys.argv) > 3 and os.path.exists(sys.argv[3]):
    for l in open(sys.argv[3]).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[0]: par[q[0].lower()] = q[1].lower()
def read(p):
    d = {}
    for l in open(p, errors='replace'):
        m = R.match(l.strip())
        if m: d.setdefault(m.group(2), set()).update(par.get(x.lower(), x.lower()) for x in (m.group(1), m.group(3)))
    return d
ex = set(open(sys.argv[4]).read().split()) if len(sys.argv) > 4 and os.path.exists(sys.argv[4]) else set()
n, h = read(sys.argv[1]), read(sys.argv[2])
for s in sorted(n):
    out = [s] if s not in h else ['%s\t+%s' % (s, x) for x in sorted(n[s] - h[s])]
    for l in out: print(('excused (HOME_FIX_NEXT) ' + l) if s in ex else l, file=sys.stderr if s in ex else sys.stdout)
