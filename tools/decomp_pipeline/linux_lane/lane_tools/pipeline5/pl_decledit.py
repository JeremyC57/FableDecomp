#!/usr/bin/env python3
"""pl_decledit.py DECL.tsv [--pickany] : the declaration edit (owner 2026-12-18, EXTRA_RULES "strong local copies" rules 1 and 4) in FABLE_ROOT,
in place (the reset guard first). For each line (copy, symbol, home): find symbol's definition in the copy row's own source (autoport
find_def) and turn exactly that copy into the shared declaration:
  rule 1 (default): an out-of-class, non-inline definition (a strong copy) is deleted (the class already declares it; a redeclaration is C2761);
  rule 4 (--pickany, owner "do it" 2026-12-18): also an in-class body (its initializer list and body become `;`, the declaration stays) or an
    out-of-class `inline` definition (deleted). respell_batch build --decl --pickany then requires the HEAD copy to be COMDAT selection 2 and
    the home strong.
A preprocessor line find_def's return-type walk-up takes in (`#pragma`, `#endif`, `#include` directly above a line-initial definition) stays.
Skipped, with the reason in DECL.tsv.skipped (respell_batch build --decl drops those lines and copies them to LEFT.tsv): a definition inside
a `#define` (a macro other classes expand: rewrite only the class's own use, by HAND.patch), a template, a definition whose parameter count
differs from the symbol's (the wrong overload), an in-class / inline body without --pickany, a definition not in the row source, a row not
in the catalog. A row pl_decl.sh's HAND.patch already changed keeps the hand edit."""
import os, sys, re, subprocess
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.path.insert(0, HERE + '/autoport')
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'naming_batch'))


def _in_define(t, st, rb):
    """the definition text [st, rb] sits in a #define: its logical line starts with `#`, or a line of it continues with `\\`"""
    ls = st
    while ls > 0 and t[:ls - 1].rstrip('\r').endswith('\\'): ls = t.rfind('\n', 0, ls - 1) + 1
    if t[ls:].lstrip().startswith('#'): return True
    ls = t.rfind('\n', 0, st) + 1   # the physical line the definition starts on
    if t[ls:st].lstrip().startswith('#'): return True
    return any(l.rstrip('\r').endswith('\\') for l in t[ls:rb + 1].split('\n'))


def _nparams(ps):
    ps = [p for p in ps if p.strip()]
    return 0 if ps in ([], ['void']) else len(ps)


def edit(t, cls, name, nparams=None, pickany=False):
    """-> (new_text, kind) with kind 'delete' / 'inclass', or (None, reason). t is the row source; cls / name as parse_sym gives them;
    nparams the symbol's parameter count (None: not checked)."""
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
    if st > lb: return None, 'the definition starts on a preprocessor line (a single-line #define)'
    if _in_define(t, st, rb): return None, 'the definition is inside a #define (a macro other classes expand)'
    if '#' in ''.join(l.lstrip()[:1] for l in t[st:rb + 1].splitlines()): return None, 'a preprocessor line inside the definition'
    if re.match(r'\s*template\b', m[st:lb]) or re.search(r'\btemplate\s*<', m[st:lb]): return None, 'template definition'
    inl = bool(re.search(r'\binline\b|__forceinline', m[st:lb]))
    if not fd['qualified'] and cls:
        if not pickany: return None, 'in-class body (pick-any: rule 4 needs --pickany)'
        nb = r'\b' if (name[:1].isalnum() or name[:1] == '_') else r'(?<![\w~])'
        nm = re.escape(name) if not name.startswith('~') else r'~\s*' + re.escape(name[1:])
        x = None
        for x in re.finditer(r'%s%s\s*\(' % (nb, nm), m[st:lb]): pass
        if not x: return None, 'in-class declarator not found'
        p1 = AP.match(m, st + x.end() - 1, '(', ')')
        if p1 < 0 or p1 > lb: return None, 'in-class declarator not found'
        y = re.match(r'\s*(const\b)?', m[p1 + 1:lb]); cut = p1 + 1 + y.end()
        if re.sub(r'\s', '', m[p1 + 1:cut]) != re.sub(r'\s', '', 'const' if y.group(1) else ''): return None, 'in-class declarator not understood'
        return t[:cut].rstrip(' \t') + ';' + t[rb + 1:], 'inclass'
    if inl and not pickany: return None, 'inline definition (pick-any: rule 4 needs --pickany)'
    return t[:st] + t[rb + 1:], 'delete'


def main():
    import p5cfg as C
    import autoport as AP
    import decl_check as DC
    args = [x for x in sys.argv[1:] if not x.startswith('--')]; pickany = '--pickany' in sys.argv
    C.export_env(); C.require_guard(); W = C.ROOT
    rows, err = DC.read_tsv(args[0], ('copy', 'symbol', 'home'))
    if err: sys.exit('pl_decledit: ' + err)
    ent = AP.CP.catalog(W); n = 0; skipped = []
    hand = set(subprocess.run(['git', '-C', W, 'diff', '--name-only', '--', 'rebuild/src/compiled'], capture_output=True, text=True).stdout.split())
    for r in rows:
        o = r['copy'].lower(); s = r['symbol']
        def skip(why): skipped.append((o, s, why)); print('SKIP', o, why)
        if o not in ent: skip('not a catalog row'); continue
        p = W + '/rebuild/src/compiled/' + ent[o]['Source']; t = open(p, encoding='utf-8', errors='replace', newline='').read()
        if os.path.relpath(p, W) in hand:   # pl_decl.sh applied a HAND.patch to this row before this run: its edit is the hand one
            print('HAND', o, s[:90]); n += 1; continue
        q = AP.parse_sym(s) if s.startswith('?') else None
        cls, name = (q['cls'].split('::')[-1], q['name']) if q else ('', re.sub(r'^[_@]|@\d+$', '', s))
        nt, kind = edit(t, cls, name, len(q['params']) if q else None, pickany)
        if nt is None: skip(kind); continue
        open(p, 'w', encoding='utf-8', newline='').write(nt); n += 1; print('DECL' if kind == 'delete' else 'DECL_INCLASS', o, s[:90])
    with open(args[0] + '.skipped', 'w') as f:
        for x in skipped: f.write('\t'.join(x) + '\n')
    print('decl edits: %d applied, %d skipped' % (n, len(skipped)))


if __name__ == '__main__':
    main()
