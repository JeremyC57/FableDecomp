#!/usr/bin/env python3
"""clone_size.py [INCLUDE_DIR ...]: sizeof lines of the creature action headers against Fable.exe.

A class with its own Clone (slot 11 of its table) allocates a new object there: the constant pushed for operator new is the size of
the class in Fable.exe. A `sizeof(Class) == N` line with another N means a missing or wrong member (C_ACTION_10, 2026-12-26:
CCreatureAction_ScorpionTailPlunge without TargetPos). Not judged: a Clone that several tables share (inherited, it makes a base
object) and one that pushes no constant. Classes without a sizeof line are listed. INCLUDE_DIR: default rebuild/include; for a kit
give KIT/stage/rebuild/include. Reads $FABLE_EXE and rebuild/manifest/rtti-vtables.tsv; run in the repo root. Exit 1: a difference."""
import collections, glob, os, re, struct, sys

CLONE = 11


def pushed_size(code):
    """The first `push imm32` in the first 20 bytes of a Clone, or None."""
    for i in range(min(20, len(code) - 4)):
        if code[i] == 0x68:
            n = struct.unpack_from('<I', code, i + 1)[0]
            if 0 < n <= 0x4000:
                return n
    return None


def headers(dirs):
    """{class: set of sizes its headers assert} for each class with a body."""
    out = {}
    for d in dirs:
        for f in glob.glob(os.path.join(d, '**', '*.h'), recursive=True):
            t = open(f, encoding='utf-8', errors='replace').read()
            for c in re.findall(r'^\s*(?:class|struct)\s+(CCreatureAction_\w+)\b[^;{]*\{', t, re.M):
                out.setdefault(c, set()).update(int(x, 0) for x in re.findall(r'sizeof\(%s\)\s*==\s*(0x[0-9a-fA-F]+|\d+)' % c, t))
    return out


def judge(tables, word, code, hdr):
    """(differences, classes without a sizeof line, number of classes compared)"""
    clone = {c: word(t + 4 * CLONE) for c, t in tables.items()}
    shared = collections.Counter(clone.values())
    bad, none, n = [], [], 0
    for c in sorted(hdr):
        if c not in clone or shared[clone[c]] > 1:
            continue
        size = pushed_size(code(clone[c]))
        if size is None:
            continue
        if not hdr[c]:
            none.append((c, size))
            continue
        n += 1
        if hdr[c] != {size}:
            bad.append((c, clone[c], size, sorted(hdr[c])))
    return bad, none, n


def main(argv):
    exe = open(os.environ['FABLE_EXE'], 'rb').read()
    tables = {}
    for l in open('rebuild/manifest/rtti-vtables.tsv', encoding='utf-8'):
        p = l.split('\t')
        if p[0].startswith('CCreatureAction_'):
            tables[p[0]] = int(p[1], 16)
    word = lambda a: struct.unpack_from('<I', exe, a - 0x400000)[0]
    code = lambda a: exe[a - 0x400000:a - 0x400000 + 24] if 0x401000 <= a < 0x1220000 else b''
    bad, none, n = judge(tables, word, code, headers(argv or ['rebuild/include']))
    for c, a, size, h in bad:
        print('DIFFERENT %s: Clone 0x%08X allocates 0x%X, header says %s' % (c, a, size, ', '.join('0x%X' % x for x in h)))
    for c, size in none:
        print('no sizeof line: %s, 0x%X in Fable.exe' % (c, size))
    print('compared %d, different %d, without a sizeof line %d' % (n, len(bad), len(none)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
