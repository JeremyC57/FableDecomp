p='tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py'; t=open(p,newline='').read()
def r(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a[:90]); t=t.replace(a,b)
r('''def real_renames(renames, selfs):
''','''def unit_of(o, ent):
    """the source file that is compiled for the row: its own, or the end of its chain of `#include "../src/compiled/..."` lines (Option S and EH funclet rows)"""
    s = ent[o]['Source'] if o in ent else ''; seen = set()
    while s and s not in seen:
        seen.add(s); f = os.path.join('rebuild', 'src', 'compiled', s)
        m = re.search(r'^[ \\t]*#[ \\t]*include[ \\t]*"\\.\\./src/compiled/([^"]+)"', open(f, encoding='utf-8', errors='replace').read(), re.M) if os.path.isfile(f) else None
        if not m: break
        s = m.group(1)
    return s
def unit_rename(o, x, selfs, ent):
    """(q, new name) when x, the name of row o, is the old self of another row q of the same unit that selfs {row: (old, new)} respells; else None"""
    n = lambda s: re.sub(r'\\?A0x[0-9a-f]{8}', '?A0x', s or '')
    return next(((q, p) for q, (y, p) in sorted(selfs.items()) if x and q != o and n(x) == n(y) != n(p) and unit_of(q, ent) == unit_of(o, ent) != ''), None)
def unwind_self(o, x, selfs, ent, hs, ns, mp):
    """(NE3_ITEM_TABLE_1, 2026-12-23) an EH funclet row is graded inside its parent's object and carries the parent's name: when the parent's self is respelt,
    the row takes the same respell without a line of its own in KIT.tsv or HAND.tsv. mp with that self line. It names no target: the name's address
    is the parent's, and a reloc_bindings line for the unwind row would give it a second one."""
    u = unit_rename(o, x, selfs, ent)
    if not u or x not in hs or u[1] not in ns: return mp
    return [(a, b, l) for a, b, l in mp if (a, b) != (x, u[1])] + [(x, u[1], dict(owner=o, target='', X=x, P=u[1], self='y', unit=u[0]))]
STALE = 'a row keeps the name that a row of the same unit gives up in this kit, and its object no longer defines it (gate step 5, "pk leaf line"); an unwind row needs its self_symbols line or a new // Leaf: line, another row its own self line in KIT.tsv or HAND.tsv: '
def stop_stale(rows, leaf, selfs, ent):
    """stops the build when a row of the kit would keep such a name in OWNERS.tsv. leaf: {row: the name OWNERS.tsv gives it}"""
    bad = [(o, leaf.get(o)) + u for o in sorted(rows) for u in [unit_rename(o, leaf.get(o), selfs, ent)] if u]
    if bad: sys.exit(STALE + '; '.join('%s has %s, 0x%s is now %s' % (o, x[:90], q.upper(), p[:90]) for o, x, q, p in bad[:10]) + (' (%d rows)' % len(bad) if len(bad) > 10 else ''))
def planned(rows, L, hand, P_, sself, ent, fun):
    """({row: leaf}, {row: (old, new)}) as KIT.tsv and HAND.tsv ask for, before any proof has run; an unwind row with a self line follows its parent"""
    d = {l['owner']: (l['X'], l['P']) for l in L if l.get('self') == 'y' and l['X'] != '-'}
    for o in rows:
        for old, new, _ in hand.get(o, []):
            if old == P_.get(o + '#self'): d[o] = (old, new)
    own = {o: d[o][1] if o in d else owner_leaf(o, P_, sself, ent) for o in rows}
    for o in fun:
        u = unit_rename(o, P_.get(o + '#self') or sself.get(o), d, ent) if o not in d else None
        if u: own[o] = u[1]
    return own, d
MULTI = 'PLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x%s.'
def self_multi_ok(selfs, fun, ent, have=()):
    """the SELF_MULTI_OK.tsv lines (gate step 3c) for the unwind rows whose self is respelt: one for the row and one for its parent; the author's lines come first"""
    out = [tuple(x) for x in have]; got = {x[:2] for x in out}
    for o in sorted(set(fun) & set(selfs)):
        p = selfs[o][1]; par = next((q for q in sorted(selfs) if q not in fun and selfs[q][1] == p and unit_of(q, ent) == unit_of(o, ent)), '')
        for q in (o, par) if par else ():
            if (p, q) not in got: got.add((p, q)); out.append((p, q, MULTI % par.upper()))
    return out

def real_renames(renames, selfs):
''')
r('''    if nol: sys.exit(NO_LEAF % (len(nol), ' '.join(nol)))
    nd = next(''','''    if nol: sys.exit(NO_LEAF % (len(nol), ' '.join(nol)))
    ssl_ = self_lines(); pl_ = planned(rows, L, hand, P_, ssl_, ent, fun_); stop_stale(rows, pl_[0], pl_[1], ent)
    nd = next(''')
r('''            mp.append((old, new, ln)); seen.add((old, new))
        if not mp and o not in eqd''','''            mp.append((old, new, ln)); seen.add((old, new))
        if o in fun_: mp = unwind_self(o, P_.get(o + '#self') or ssl_.get(o), selfs, ent, hs, ns, mp)
        if not mp and o not in eqd''')
r('''            if ln.get('maponly'): continue
            far = ''','''            if ln.get('maponly') or ln.get('unit'): continue
            far = ''')
r('''    if nol: sys.exit(NO_LEAF % (len(nol), ' '.join(nol)))   # build() asks the same before the proofs (leafless)
''','''    if nol: sys.exit(NO_LEAF % (len(nol), ' '.join(nol)))   # build() asks the same before the proofs (leafless)
    stop_stale(ok, leaf_, selfs, ent)   # build() asks the same with the planned names
    fun = {o for o in ok if FR.is_funclet(FR.row_text(o))}; smf = 'SELF_MULTI_OK.tsv'
    sma = next((os.path.join(x, smf) for x in (out, os.path.dirname(os.path.abspath(a.kit))) if os.path.exists(os.path.join(x, smf))), '')
    sml = self_multi_ok(selfs, fun, ent, [l.split('\\t') for l in open(sma, encoding='utf-8').read().splitlines()[1:] if l.strip()] if sma else [])
    if sml: W(smf, 'symbol\\taddress\\treason\\n', sml)
''')
r('''hgrade.get(o, 'RELOCATION_MATCH'), p) for o, (x, p) in selfs.items()])
''','''hgrade.get(o, 'RELOCATION_MATCH'), 'Unwind@' + o if o in fun else p) for o, (x, p) in selfs.items()])
''')
open(p,'w',newline='').write(t)
