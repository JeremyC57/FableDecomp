#!/usr/bin/env python3
"""count_declared.py <out.tsv>: brief item 1 step 1. For each NF498 SCREEN_BE self_madeup / class_move address (877), the real class
(scope of the PDB spelling) and member; whether a shared header under rebuild/include defines that class; whether that header
declares the member (whole-word `Name(` / `~Class(` inside a `class|struct <Class>` body, any branch); whether it names the address.
Prints the totals. Run from the repo root with python3 -I -B. Reads only."""
import sys, csv, re, os, collections
P = 'rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'
rows = [r for r in csv.DictReader(open(P), delimiter='\t') if r['screen'] in ('self_madeup', 'class_move')]

def parse(sym):
    """(class, member) of a mangled member symbol; ctor -> class, dtor -> ~class, operators -> None."""
    m = re.match(r'\?\?([0-9A-Z_][0-9A-Z]?)(\w+?)@', sym)
    if sym.startswith('??'):
        code = sym[2]
        if code == '0' or code == '1':
            m = re.match(r'\?\?[01](\w+)@', sym); c = m.group(1) if m else None
            return (c, (c if code == '0' else '~' + c)) if c else (None, None)
        return None, None
    m = re.match(r'\?(\w+)@(\w+)@', sym)
    return (m.group(2), m.group(1)) if m else (None, None)

# index: class name -> header files that define it (`class X` / `struct X` followed by `{` or `:`)
hdr_of = collections.defaultdict(list); texts = {}
for dp, dn, fn in os.walk('rebuild/include'):
    for f in fn:
        if not f.endswith(('.h', '.hpp', '.inl')): continue
        p = os.path.join(dp, f)
        try: t = open(p, encoding='utf-8', errors='replace').read()
        except OSError: continue
        texts[p] = t
        for m in re.finditer(r'^\s*(?:class|struct)\s+(?:FABLE_\w+\s+)?(\w+)\s*(?::[^;{]*)?\{', t, re.M):
            hdr_of[m.group(1)].append(p)

def class_bodies(t, cls):
    out = []
    for m in re.finditer(r'^\s*(?:class|struct)\s+(?:FABLE_\w+\s+)?' + re.escape(cls) + r'\s*(?::[^;{]*)?\{', t, re.M):
        i = m.end(); d = 1
        while i < len(t) and d:
            if t[i] == '{': d += 1
            elif t[i] == '}': d -= 1
            i += 1
        out.append(t[m.end():i])
    return out

res = []; cnt = collections.Counter()
for r in rows:
    cls, mem = parse(r['target_symbol']); a = r['target']
    hs = hdr_of.get(cls, []) if cls else []
    eng = [h for h in hs if h.startswith('rebuild/include/engine/') and '/_quarantine/' not in h]
    hdecl = ''; named = ''
    for h in (eng or hs):
        for b in class_bodies(texts[h], cls):
            if mem and re.search(r'(?<![\w~])' + re.escape(mem) + r'\s*\(', b): hdecl = hdecl or h
        if ('0x' + a.upper()) in texts[h].upper() or ('0x' + a) in texts[h]: named = named or h
    state = ('no_class' if not cls else 'no_header' if not hs else 'declared' if hdecl else 'header_no_member')
    cnt[state] += 1; cnt['named'] += bool(named)
    res.append((a, r['stream'], r['screen'], cls or '-', mem or '-', state, hdecl or (eng or hs or ['-'])[0], 'y' if named else 'n'))
with open(sys.argv[1], 'w') as o:
    o.write('address\tstream\tscreen\tclass\tmember\tstate\theader\taddr_named\n')
    for x in res: o.write('\t'.join(x) + '\n')
print(len(rows), dict(cnt))
by = collections.Counter((x[1], x[5]) for x in res); print(sorted(by.items()))
