#!/usr/bin/env python3
"""catalog_edits.py KIT_DIR [ROOT]: gate step 1b. Edits of landed rows' catalog entries, and library records that a kit retires.
CATALOG_EDITS.tsv  (address field old new)  build_candidates.ps1: the HEAD value must be OLD. OLD `-`: the field is absent and is added (before PassPattern, else last).
                   NEW `-`: the field is removed; only a Grade `toolchain_library` can go, when the row turns into compiled C++.
LIBSIG_RETIRE.tsv  (address symbol reason)  library_signatures.tsv: the one record of that address and symbol goes. The row must not be
                   (or no longer be) graded toolchain_library, so a library row can never lose its proof record.
Nothing is written unless every line applies."""
import csv, re, sys


def rows(p):
    try: f = open(p, encoding='utf-8')
    except FileNotFoundError: return []
    with f: return list(csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE))


def block(t, a):
    m = re.search(r"\[pscustomobject\]@\{(\r?\n)        Address = '%s'\r?\n" % a, t); assert m, (a, 'no catalog row')
    return m.start(), t.index('    }', m.end()), m.group(1)


def field(blk, f): return re.search(r"^        %s = '([^']*)'(\r?\n|\r?$)" % re.escape(f), blk, re.M)


def edit(t, L):
    for r in L:
        a, f, old, new = r['address'].lower(), r['field'], r['old'], r['new']; s, e, nl = block(t, a); blk = t[s:e]; cur = field(blk, f)
        if old == '-':
            assert cur is None, (a, f, 'present at HEAD'); assert new != '-', (a, f, 'nothing to do')
            i = blk.find('        PassPattern'); i = len(blk) if i < 0 else i   # a library row has no PassPattern: the field goes last
            blk = blk[:i] + f"        {f} = '{new}'" + nl + blk[i:]
        else:
            assert cur and cur.group(1) == old, (a, f, cur.group(1) if cur else None)
            if new == '-':
                assert (f, old) == ('Grade', 'toolchain_library'), (a, f, 'only Grade toolchain_library can be removed'); blk = blk[:cur.start()] + blk[cur.end():]
            else: blk = blk[:cur.start(1)] + new + blk[cur.end(1):]
        t = t[:s] + blk + t[e:]
    return t


def retire(t, L, cat):
    out = t.split('\n')
    for r in L:
        a = r['address'].lower(); assert r['reason'].strip(), (a, 'no reason')
        hit = [i for i, l in enumerate(out) if l.split('\t')[0] == a and l.split('\t')[4:5] == [r['symbol']]]; assert len(hit) == 1, (a, r['symbol'], len(hit), 'records')
        s, e, _ = block(cat, a); g = field(cat[s:e], 'Grade'); assert not g or g.group(1) != 'toolchain_library', (a, 'is still graded toolchain_library')
        del out[hit[0]]
    return '\n'.join(out)


def main(kit, root='.'):
    C, R = rows(kit + '/CATALOG_EDITS.tsv'), rows(kit + '/LIBSIG_RETIRE.tsv')
    if not C and not R: return
    p, q = root + '/rebuild/build_candidates.ps1', root + '/rebuild/oracles/library_signatures.tsv'
    raw = open(p, 'rb').read(); bom = raw[:3] == b'\xef\xbb\xbf'; t = edit(raw.decode('utf-8-sig'), C)
    l = retire(open(q, encoding='utf-8', newline='').read(), R, t) if R else None
    open(p, 'wb').write(('\ufeff' if bom else '').encode() + t.encode('utf-8')); print('catalog edits', len(C))
    if R: open(q, 'w', encoding='utf-8', newline='').write(l); print('library records retired', len(R))


if __name__ == '__main__': main(*sys.argv[1:])
