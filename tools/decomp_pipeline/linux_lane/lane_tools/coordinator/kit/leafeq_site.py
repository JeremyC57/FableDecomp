#!/usr/bin/env python3
"""leafeq_site.py <kit> <gate log folder> : the kit file LEAFEQ_SITE.tsv (address, section, offset, head_name, new_name), read only under leafeq.py --eh.
A rename map has one new name per old name. HEAD's object of an EH funclet row can use one name for two retail functions, one called by the parent and one
by the funclet (first 0x01216C00: the parent calls 0x00CB1890, the funclet jumps to 0x00CA7A10, HEAD names both ??1CMember_00ca7a20). Then one line here
names one relocation in the funclets of the row's parent: section is its number in the `section N` lines of leafeq --eh, offset is hex. The line is accepted (sites) only when
  1. the relocation at exactly that place is REL32 in both objects, with head_name in HEAD's and new_name in the new one, in the .text$x section of the
     row's funclet and inside a funclet: from a `$L` label to the next symbol of the section, never in the handler. The parent's other funclets stand in
     the same section, so each of its funclet rows compares them all and needs the line too (GEN, 2026-12-22, first 0x012113B4 under 0x00C104F0: two
     lists in one function, HEAD names both base destructors ??1CTypedListBase, retail has 0x00C098C0 and 0x00C09B60). The rule is the same there:
  2. the byte before the field is E8 or E9, the same in both objects and in Fable.exe, and the field holds no addend;
  3. the target decoded from Fable.exe at the row's address plus the distance of the field from the row's own label is the one address new_name has in
     reloc_bindings.tsv after the kit;
  4. head_name has one address in HEAD's reloc_bindings.tsv, another one than that target, or none;
  5. the row's map gives another new name for head_name.
Every line that does not fit is a FAIL. Everything else, all bytes included, is compared as without the file.
Run as a command (end of land_check step 7d): every line of the file was used by the row's comparison, and one paragraph of the kit's README.md names the
row and the two retail functions. Prints how many lines were used; exit 1 with the reasons otherwise. No bytes printed."""
import os, re, struct, sys
sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
from objeq_rename import N
FILE, HEAD = 'LEAFEQ_SITE.tsv', ['address', 'section', 'offset', 'head_name', 'new_name']
def read(kit):
    """([(address, section, offset, head name, new name)], errors) of the kit's file; no file is no line"""
    p = os.path.join(kit, FILE)
    if not os.path.exists(p): return [], []
    L = open(p, encoding='utf-8').read().splitlines(); out, bad = [], []
    if not L or L[0].split('\t') != HEAD: bad.append('%s: the header is not %s' % (FILE, ', '.join(HEAD)))
    for l in L[1:]:
        q = [x.strip() for x in l.split('\t')]
        if len(q) != 5 or not re.fullmatch('[0-9a-f]{8}', q[0]) or not re.fullmatch('[0-9]+', q[1]) or not re.fullmatch('(0x)?[0-9a-f]+', q[2]) or not q[3] or not q[4]:
            bad.append('%s: not a line of five filled columns: %s' % (FILE, l[:160])); continue
        x = (q[0], int(q[1]), int(q[2], 16), N(q[3]), N(q[4]))
        if any(y[:3] == x[:3] for y in out): bad.append('%s: two lines for one place: %s section %d +0x%x' % ((FILE,) + x[:3]))
        out.append(x)
    return out, bad
def bindings(path):
    out = {}
    for q in (l.split('\t') for l in open(path, encoding='utf-8', errors='replace').read().splitlines()[1:]):
        if len(q) > 1: out.setdefault(N(q[0]), set()).add(q[1].strip().lower())
    return out
def retail(exe, va, n):
    """n bytes of the image at va, or None"""
    d = open(exe, 'rb').read() if os.path.exists(exe) else b''
    if len(d) < 0x40: return None
    pe = struct.unpack_from('<I', d, 0x3c)[0]; k, op = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]; r = va - struct.unpack_from('<I', d, pe + 52)[0]
    for i in range(k):
        _, v, rs, rp = struct.unpack_from('<IIII', d, pe + 24 + op + 40 * i + 8)
        if v <= r and r + n <= v + rs: return d[rp + r - v:rp + r - v + n]
def field(s, sec, offset, off):
    """(name, opcode, why not) of the REL32 field at section number sec, offset, in the row's funclet (at off) or another one of the same parent; s: a leafeq_eh.Side"""
    if not 0 < sec <= len(s.tied) or s.secs[s.ks[sec] - 1]['name'] != '.text$x': return '', 0, 'section %d is no .text$x tied to the parent' % sec
    k = s.ks[sec]; c = s.secs[k - 1]; at = {y['value'] for y in s.syms.values() if y['sec'] == k and not (y['cls'] == 3 and y['name'].startswith('.'))}
    if off not in at: return '', 0, 'the row\'s funclet does not stand in section %d' % sec
    lab = {y['value'] for y in s.syms.values() if y['sec'] == k and y['name'].startswith('$L')}; other = {y['value'] for y in s.syms.values() if y['sec'] == k and y['cls'] in (2, 3) and y['name'][:1] not in '.$'}
    start = max([v for v in at if v < offset] or [0]); end = min([v for v in at if v > start] + [c['size']]); r = [(t, N(s.syms[j]['name'])) for o, j, t in c['rel'] if o == offset]
    if start not in lab or start in other or offset + 4 > end: return '', 0, '+0x%x is in no funclet of the parent (+0x%x to +0x%x)' % (offset, start, end)
    if len(r) != 1 or r[0][0] != 20: return '', 0, 'no REL32 relocation at +0x%x' % offset
    if c['raw'][offset:offset + 4] != bytes(4): return '', 0, 'the field at +0x%x holds an addend' % offset
    return r[0][1], c['raw'][offset - 1], ''
def sites(kit, row, exe, head_table, new_table, a, b, off, m):
    """({(section, offset): new name}, lines to print, errors) for the row; a, b: leafeq_eh.Side of HEAD and new; off: the funclet; m: the map"""
    L, bad = read(kit); L = [x for x in L if x[0] == row]; ok, out = {}, []
    if not L: return ok, out, bad
    hb, nb = bindings(head_table), bindings(new_table)
    for _, sec, offset, old, new in L:
        w = []; (ho, hc, hw), (no, nc, nw) = field(a, sec, offset, off), field(b, sec, offset, off); va = int(row, 16) + offset - off
        for side, why, have, want in (('HEAD', hw, ho, old), ('new', nw, no, new)):
            if why: w.append('%s: %s' % (side, why))
            elif have != want: w.append('%s names %s there, not %s' % (side, have, want))
        x = retail(exe, va - 1, 5); t = '%08x' % ((struct.unpack_from('<i', x, 1)[0] + va + 4) & 0xffffffff) if x else ''
        if not x: w.append('Fable.exe holds no bytes at 0x%08x' % va)
        elif not hw and not nw and (hc not in (0xe8, 0xe9) or not hc == nc == x[0]): w.append('the byte before the field is not one E8 or E9 in HEAD, new and Fable.exe')
        n, h = sorted(nb.get(new, ())), sorted(hb.get(old, ()))
        if x and n != [t]: w.append('Fable.exe goes to 0x%s there; %s stands for %s after the kit' % (t, new, ' '.join(n) or 'no address'))
        if len(h) > 1 or h == [t]: w.append('%s stands for %s at HEAD, not for one other address than 0x%s or none' % (old, ' '.join(h), t))
        if m.get(old) in (None, new): w.append('the map gives %s for %s, so the line is not needed' % (m.get(old, 'no new name'), old))
        p = '%s section %d +0x%x' % (row, sec, offset)
        if w: bad += ['%s: %s: %s' % (FILE, p, y) for y in w]
        else: ok[sec, offset] = new; out.append('LEAFEQ_SITE %s: %s -> %s, retail 0x%s; elsewhere %s, at HEAD %s' % (p, old, new, t, m[old], '0x' + h[0] if h else 'without address'))
    out.append('LEAFEQ_SITE lines used: %d of %d' % (len(ok), len(L))); return ok, out, bad
def main(kit, logs):
    L, bad = read(kit); used = 0; rd = lambda p: open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''; readme = re.split(r'\n\s*\n', rd(os.path.join(kit, 'README.md')).replace('\r\n', '\n').lower())
    for row, sec, offset, old, new in L:
        p = '%s section %d +0x%x' % (row, sec, offset); t = rd(os.path.join(logs, 'LEAFEQ_%s.txt' % row)); g = [l for l in t.splitlines() if l.startswith('LEAFEQ_SITE %s: %s -> %s, retail 0x' % (p, old, new))]
        if len(g) != 1 or not (t.splitlines() or [''])[-1].startswith('LEAFEQ PASS (--eh'): bad.append('%s: %s: the line was not used' % (FILE, p)); continue
        used += 1; need = [row] + re.findall(r'(?:retail|at HEAD) 0x([0-9a-f]{8})', g[0])
        if not any(all(x in q for x in need) for q in readme): bad.append('%s: %s: no paragraph of README.md names the row and the retail functions (%s)' % (FILE, p, ' '.join('0x' + x for x in need)))
    for x in bad: print(x)
    print('LEAFEQ_SITE.tsv: %d of %d lines used' % (used, len(L))); return 1 if bad else 0
if __name__ == '__main__':
    if len(sys.argv) != 3: sys.exit(__doc__)
    sys.exit(main(*sys.argv[1:]))
