#!/usr/bin/env python3
"""pl_hthin.py HTHIN.tsv : the home change of owner rule 3 (EXTRA_RULES "strong local copies", 2026-12-18) in its tested in-place form, in
FABLE_ROOT, in place (the reset guard first). The owner described the header-body form (the body moves to the class header as an opt-in and
the home becomes an Option S thin row); this is the in-place equivalent the 20-home pilot tested: the body stays in a copy row's own source,
marked `inline`, and the home becomes an Option S thin row of that copy row (the 0x004FB310 form).
HTHIN.tsv columns home, parent, copy, symbol, edit [, new_leaf]: one line per (home, copy row). parent is the copy row whose TU will emit the
symbol as a pick-any COMDAT (the same on every line of a home); edit is `inline` (the copy's own out-of-class definition gets `inline `),
`decl` (the copy's out-of-class definition is deleted: the class already declares it) or `none` (the copy is already pick-any: an in-class or
header-inline body). new_leaf (optional) is the home's leaf spelling after the change (a W1 respell: the home row took an older spelling).
  1. each copy row's edit (autoport find_def; skipped inside a #define, a template, on the wrong overload, or when the body is not there);
  2. the home becomes the thin row (a home with no `// Leaf:` line gets the census one from respell_batch's comment step): its leading comment block (an old `// Shape:` / `// TU:` paragraph replaced; `// Leaf:` respelled to
     new_leaf when given), one `// TU:` paragraph, and `#include "../src/compiled/<parent source>"`.
A home with any skipped line is skipped whole (every edit of it restored): the copies and the home are one edit.
respell_batch build --hthin proves each home with its copies (naming_batch/respell_batch.py). Skipped homes go to HTHIN.tsv.skipped
(home, copy, reason)."""
import os, sys, re
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.path.insert(0, HERE + '/autoport')
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'naming_batch'))
from pl_decledit import _in_define, _nparams

LEAF = re.compile(r'(?m)^//\s*Leaf:\s*(\S+)')
COLS = ('home', 'parent', 'copy', 'symbol', 'edit')


def copy_edit(t, cls, name, kind, nparams=None):
    """-> (new_text, '') with the copy's own out-of-class definition marked `inline` (kind inline) or deleted (kind decl), or (None, reason)"""
    import autoport as AP
    m = AP.mask(t)
    try: fd = AP.find_def(t, m, cls, name)
    except Exception: fd = None
    if not fd: return None, 'definition not in the row source'
    if nparams is not None and _nparams(fd['params']) != nparams:
        return None, 'the definition found has %d parameters, the symbol %d (another overload)' % (_nparams(fd['params']), nparams)
    lb, rb = fd['body']; st = fd['start']
    if rb < 0: return None, 'no closing brace'
    while True:   # never take a preprocessor line with the definition
        le = t.find('\n', st)
        if le < 0 or not t[st:le].lstrip().startswith('#'): break
        st = le + 1
    if st > lb: return None, 'the definition starts on a preprocessor line'
    if _in_define(t, st, rb): return None, 'the definition is inside a #define (never edit inside a shared macro)'
    if re.search(r'\btemplate\s*<', m[st:lb]): return None, 'template definition'
    if not fd['qualified'] and cls: return None, 'in-class body (already pick-any: plan it as edit none)'
    if re.search(r'\binline\b|__forceinline', m[st:lb]): return None, 'already inline (plan it as edit none)'
    if kind == 'inline': return t[:st] + 'inline ' + t[st:], ''
    if kind == 'decl': return t[:st] + t[rb + 1:], ''
    return None, 'unknown edit %s' % kind


def thin_text(home_text, parent_addr, parent_source, leaf, new_leaf='', edit_none=False):
    """the home as an Option S thin row of the parent: its leading comment block (minus an old Shape / TU paragraph), a TU paragraph, the include"""
    lines = home_text.replace('\r\n', '\n').split('\n'); head = []
    for l in lines:
        if l.startswith('#pragma'): continue   # a leading pragma (e.g. optimize) belongs to the home's own code, which goes
        if not l.startswith('//'): break
        head.append(l)
    keep = []; drop = False
    if new_leaf and not any(LEAF.match(l) for l in head): keep.append('// Leaf: ' + new_leaf)
    for l in head:
        if re.match(r'//\s*(Shape|TU):', l): drop = True; continue
        if drop and re.match(r'//\s{2,}\S', l): continue
        drop = False
        if new_leaf and LEAF.match(l): l = '// Leaf: ' + new_leaf
        keep.append(l)
    base = os.path.basename(parent_source)
    if edit_none:   # every line of the home is edit `none`: no copy row is edited, the parent's unit emits the function from a body it already has
        keep += ['// TU: VC7.1 emits %s as a pick-any COMDAT in the landed row 0x%s (%s), whose unit' % (new_leaf or leaf, parent_addr.upper(), base),
                 '//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of',
                 '//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.',
                 '#include "../src/compiled/%s"' % parent_source, '']
        return '\n'.join(keep), ''
    keep += ['// TU: VC7.1 emits %s as a pick-any COMDAT in the landed row 0x%s (%s), whose own TU' % (new_leaf or leaf, parent_addr.upper(), base),
             '//   defines the body in place as `inline`; included below with no code of its own (the 0x004FB310 precedent). Owner rule 3',
             '//   (2026-12-18, strong local copies) in its tested in-place form; the owner described the header-body form. Option S: one',
             '//   retail compiland.',
             '#include "../src/compiled/%s"' % parent_source, '']
    return '\n'.join(keep), ''


def main():
    import p5cfg as C
    import autoport as AP
    import decl_check as DC
    import collections
    C.export_env(); C.require_guard(); W = C.ROOT
    rows, err = DC.read_tsv(sys.argv[1], COLS)
    if err: sys.exit('pl_hthin: ' + err)
    ent = AP.CP.catalog(W); skipped = []; by = collections.OrderedDict()
    for r in rows: by.setdefault(r['home'].lower(), []).append(r)
    n = 0
    for h, lst in by.items():
        par = {r['parent'].lower() for r in lst}
        def skip(c, why): skipped.append((h, c, why)); print('SKIP', h, c, why)
        if len(par) != 1: skip('-', 'the lines of the home name %d parents' % len(par)); continue
        p = par.pop()
        if p not in {r['copy'].lower() for r in lst}: skip(p, 'the parent is not one of the home\'s copy rows'); continue
        if h not in ent or p not in ent: skip('-', 'not a catalog row'); continue
        if p == h: skip(p, 'the parent is the home'); continue
        nl = {r.get('new_leaf', '') or '' for r in lst}
        if len(nl) != 1: skip('-', 'the lines of the home name different new_leaf spellings'); continue
        nl = nl.pop()
        texts = {}; bad = ''
        for r in lst:
            c = r['copy'].lower(); s = r['symbol']; k = r['edit'].strip().lower()
            if c not in ent: bad = (c, 'not a catalog row'); break
            if c == h: bad = (c, 'a copy row is the home'); break
            if k == 'none': continue
            cp = W + '/rebuild/src/compiled/' + ent[c]['Source']
            t = texts.get(cp) or open(cp, encoding='utf-8', errors='replace', newline='').read()
            q = AP.parse_sym(s) if s.startswith('?') else None
            cls, name = (q['cls'].split('::')[-1], q['name']) if q else ('', re.sub(r'^[_@]|@\d+$', '', s))
            nt, why = copy_edit(t, cls, name, k, len(q['params']) if q else None)
            if nt is None: bad = (c, why); break
            texts[cp] = nt
        if bad: skip(*bad); continue
        hp = W + '/rebuild/src/compiled/' + ent[h]['Source']
        ht = open(hp, encoding='utf-8', errors='replace', newline='').read()
        lf = LEAF.search(ht)
        tt, why = thin_text(ht, p, ent[p]['Source'], lf.group(1) if lf else lst[0]['symbol'], nl, edit_none=all(x['edit'].strip().lower() == 'none' for x in lst))   # no Leaf line: respell_batch adds the census one
        if tt is None: skip('-', why); continue
        for cp, nt in texts.items(): open(cp, 'w', encoding='utf-8', newline='').write(nt)
        open(hp, 'w', encoding='utf-8', newline='').write(tt); n += 1
        print('HTHIN', h, 'of', p, 'copies', ','.join(r['copy'].lower() + ':' + r['edit'] for r in lst))
    with open(sys.argv[1] + '.skipped', 'w') as f:
        for x in skipped: f.write('\t'.join(x) + '\n')
    print('hthin: %d homes, %d skipped' % (n, len({x[0] for x in skipped})))


if __name__ == '__main__':
    main()
