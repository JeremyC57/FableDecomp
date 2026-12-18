#!/usr/bin/env python3
"""pl_gthin.py GTHIN.tsv : the ??_G thin-row step (coordinator ruling 2026-12-18, the decl route's ??_G rows) in FABLE_ROOT, in place (the
reset guard first). GTHIN.tsv columns grow, home [, notes]: grow is a landed `??_G` row whose source carries its own copy of the class
model and of the home's function (a strong copy the link sees twice); home is the landed row that constructs the class (its TU emits the
vftable, so VC7.1 emits the ??_G there too).
  1. home edit: the home's local class model loses its stray `virtual ~<Class>();` line (exactly one, not inside a #define); VC7.1 then
     makes the destructor implicit and the home's ??_G calls the base destructor directly, as retail's does. Refused when a shared header
     (rebuild/include) declares that destructor.
  2. grow becomes an Option S thin row of home in the 0x004FB310 form: its leading comment block (description, Leaf, Retail, Identity ...;
     an old `// Shape:` / `// TU:` paragraph is replaced), one `// TU:` paragraph, and `#include "../src/compiled/<home source>"`.
respell_batch build --gthin proves the pair together: the home's leaf leafeq-equal, the rest of the home object equal except its ??_G
COMDAT, the home's ??_G comdat_cmp IDENTICAL to the grow row's HEAD copy; the thin row's ??_G leaf leafeq-equal; pk_all gains no NEQ.
The kit books the home's ??_G copy at the grow row's address (NOHOME_BOOK.tsv, nohome_copies.tsv `addr:`), for gate step 5.
Skipped pairs go to GTHIN.tsv.skipped (grow, home, reason)."""
import os, sys, re, glob
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.path.insert(0, HERE + '/autoport')
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'naming_batch'))

LEAF = re.compile(r'(?m)^//\s*Leaf:\s*(\S+)')


def gclass(leaf):
    """the class's own (innermost) name of a ??_G leaf, or None"""
    m = re.match(r'\?\?_G([A-Za-z_]\w*)@', leaf or '')
    return m.group(1) if m else None


def header_declares(inc_dir, cls):
    """shared headers under inc_dir that declare ~cls( (the dtor is then not the row model's to drop)"""
    pat = re.compile(r'~\s*%s\s*\(' % re.escape(cls)); out = []
    for p in glob.glob(os.path.join(inc_dir, '**', '*.h'), recursive=True) + glob.glob(os.path.join(inc_dir, '**', '*.hpp'), recursive=True):
        try: t = open(p, errors='replace').read()
        except OSError: continue
        if pat.search(t): out.append(os.path.relpath(p, inc_dir))
    return sorted(out)


def home_edit(t, cls):
    """-> (new_text, '') with the one `virtual ~cls();` line removed, or (None, reason)"""
    ms = list(re.finditer(r'(?m)^[ \t]*virtual[ \t]+~[ \t]*%s[ \t]*\([ \t]*(?:void)?[ \t]*\)[ \t]*;[^\n]*\n?' % re.escape(cls), t))
    if len(ms) != 1: return None, '%d `virtual ~%s();` lines in the home source (exactly one needed)' % (len(ms), cls)
    a, b = ms[0].span(); line = t[a:b].rstrip('\n').rstrip('\r')
    prev = t[:a].rstrip('\n').rsplit('\n', 1)[-1] if a else ''
    if line.endswith('\\') or prev.rstrip('\r').endswith('\\'): return None, 'the destructor declaration is inside a #define'
    if re.search(r'~\s*%s\s*\(' % re.escape(cls), t[:a] + t[b:]): return None, 'the home source names ~%s elsewhere (a definition or call)' % cls
    return t[:a] + t[b:], ''


def thin_text(grow_text, home_addr, home_source):
    """the 0x004FB310-form thin row: the grow source's leading comment block (minus an old Shape / TU paragraph), a TU paragraph, the include"""
    lines = grow_text.replace('\r\n', '\n').split('\n'); head = []
    for l in lines:
        if not l.startswith('//'): break
        head.append(l)
    lf = LEAF.search('\n'.join(head))
    if not lf or not lf.group(1).startswith('??_G'): return None, 'the grow source has no `// Leaf: ??_G...` line in its leading comments'
    keep = []; drop = False
    for l in head:
        if re.match(r'//\s*(Shape|TU):', l): drop = True; continue
        if drop and re.match(r'//\s{2,}\S', l): continue
        drop = False; keep.append(l)
    base = os.path.basename(home_source)
    keep += ['// TU: VC7.1 emits %s as a pick-any COMDAT beside the vftable, in the TU that constructs the class: the landed row' % lf.group(1),
             '//   0x%s (%s), included below with no code of its own (the 0x004FB310 / 0x00741370 precedent; coordinator ruling' % (home_addr.upper(), base),
             '//   2026-12-18: the home model\'s user-declared destructor dropped). Option S: one retail compiland.',
             '#include "../src/compiled/%s"' % home_source, '']
    return '\n'.join(keep), ''


def main():
    import p5cfg as C
    import census_pairs as CP
    import decl_check as DC
    C.export_env(); C.require_guard(); W = C.ROOT
    rows, err = DC.read_tsv(sys.argv[1], ('grow', 'home'))
    if err: sys.exit('pl_gthin: ' + err)
    ent = CP.catalog(W); skipped = []; n = 0; homes = {}
    for r in rows:
        g, h = r['grow'].lower(), r['home'].lower()
        def skip(why): skipped.append((g, h, why)); print('SKIP', g, h, why)
        if g not in ent or h not in ent: skip('not a catalog row'); continue
        if g == h: skip('grow and home are the same row'); continue
        gp = W + '/rebuild/src/compiled/' + ent[g]['Source']; hp = W + '/rebuild/src/compiled/' + ent[h]['Source']
        gt = open(gp, encoding='utf-8', errors='replace', newline='').read()
        lf = LEAF.search(gt); cls = gclass(lf.group(1) if lf else '')
        if not cls: skip('the grow row has no ??_G leaf'); continue
        hd = header_declares(W + '/rebuild/include', cls)
        if hd: skip('a shared header declares ~%s (%s)' % (cls, hd[0])); continue
        tt, why = thin_text(gt, h, ent[h]['Source'])
        if tt is None: skip(why); continue
        if h not in homes:
            ht = open(hp, encoding='utf-8', errors='replace', newline='').read()
            nt, why = home_edit(ht, cls)
            if nt is None: skip(why); continue
            open(hp, 'w', encoding='utf-8', newline='').write(nt); homes[h] = cls
        elif homes[h] != cls: skip('the home already serves ??_G of %s' % homes[h]); continue
        open(gp, 'w', encoding='utf-8', newline='').write(tt); n += 1; print('GTHIN', g, 'of', h, cls)
    with open(sys.argv[1] + '.skipped', 'w') as f:
        for x in skipped: f.write('\t'.join(x) + '\n')
    print('gthin: %d thin rows, %d homes edited, %d skipped' % (n, len(homes), len(skipped)))


if __name__ == '__main__':
    main()
