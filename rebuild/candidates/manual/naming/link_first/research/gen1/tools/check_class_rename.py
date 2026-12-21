#!/usr/bin/env python3
"""check_class_rename.py HEAD.cpp NEW.cpp OLD_CLASS NEW_CLASS : proves a ctor / dtor / operator self's class rename is a 1:1 rename of the
HEAD struct (EXTRA_RULES 2026-12-21 "generated link-only stand-in names": "a 1:1 rename of the HEAD struct with an identical body (no new
local model)"). Comments and whitespace are ignored; strings and every other token are compared.
PASS (exit 0) only when:
  1. the code-token sequence of NEW equals HEAD's with every OLD_CLASS token replaced by NEW_CLASS, and no other token differs;
  2. NEW_CLASS does not occur as a token in HEAD (no capture of an existing name) and OLD_CLASS no longer occurs in NEW;
  3. HEAD defines OLD_CLASS (struct / class OLD_CLASS ... {) exactly once and NEW defines NEW_CLASS exactly once, with equal bodies after
     the rename (so no class was added, split or reshaped).
For a kit: run it on `git show HEAD:<row source>` and the staged source of each class-rename row (ship.sh test)."""
import re, sys
TOK = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_]\w*|\d[\w.]*|\S', re.S)
def toks(t): return [m.group(0) for m in TOK.finditer(t) if not m.group(0).startswith(('//', '/*'))]
def bodies(tk, name):
    out = []
    for i in range(len(tk) - 1):
        if tk[i] in ('struct', 'class') and tk[i + 1] == name:
            j = i + 2
            while j < len(tk) and tk[j] not in ('{', ';'): j += 1
            if j < len(tk) and tk[j] == '{':
                d, k = 0, j
                while k < len(tk):
                    d += {'{': 1, '}': -1}.get(tk[k], 0); k += 1
                    if d == 0: break
                out.append(tk[i:k])
    return out
def main(h, n, old, new):
    ht, nt = toks(open(h, errors='replace').read()), toks(open(n, errors='replace').read()); bad = []
    exp = [new if x == old else x for x in ht]
    if exp != nt:
        d = next((i for i, (a, b) in enumerate(zip(exp, nt)) if a != b), min(len(exp), len(nt)))
        bad.append('token sequence differs beyond the rename at token %d: %r v %r (lengths %d v %d)' % (d, exp[d:d + 4], nt[d:d + 4], len(exp), len(nt)))
    if new in ht: bad.append('%s already a token of HEAD' % new)
    if old in nt: bad.append('%s still a token of NEW' % old)
    hb, nb = bodies(ht, old), bodies(nt, new)
    if len(hb) != 1 or len(nb) != 1: bad.append('class definitions: HEAD %d of %s, NEW %d of %s (want 1 each)' % (len(hb), old, len(nb), new))
    elif [new if x == old else x for x in hb[0]] != nb[0]: bad.append('class body differs after the rename')
    for b in bad: print(b)
    print('CLASS_RENAME %s %s -> %s' % ('PASS' if not bad else 'FAIL', old, new))
    return 1 if bad else 0
if __name__ == '__main__':
    if len(sys.argv) != 5: sys.exit(__doc__)
    sys.exit(main(*sys.argv[1:]))
