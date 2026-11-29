#!/usr/bin/env python3
"""slots483.py: NF483 triage pass 2 (a scan: run with nohup). For each (declaring base X, header, landed define block) in
work/triage_pass1.tsv, compile one TU with clang (MS ABI, -fdump-vtable-layouts): the landed includer's define/include block,
then `struct Z483 : X {}; void z483(Z483* p) { delete p; }` (the virtual delete makes clang lay out Z483's vftable, i.e. X's slots under
that define set). Parses the primary vftable (first 'VFTable for ... in Z483' / 'for Z483') -> work/vt/<n>.slots (slot<TAB>entry).
Then for each (a) row: the slot of `X::M(` (or any `::M(`) in that table v the pool's retail slot -> work/triage_slots.tsv."""
import os, re, json, subprocess, csv, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
blocks = json.load(open(A + '/work/blocks.json'))
rows = list(csv.DictReader(open(A + '/work/triage_pass1.tsv'), delimiter='\t'))
groups = collections.OrderedDict()
for r in rows:
    if r['class_ab'] != 'a' or not r['declaring']: continue
    X, h = r['declaring'].split('|')
    if r['route'] == 'A-own-header': lines = None
    else:
        g = re.search(r'guards (\S+)\)', r['reason']); gl = g.group(1) if g else 'none'
        key = '%s|%s' % (h, '' if gl == 'none' else gl)
        lines = blocks.get(key, ['', []])[1]
    if lines is None or not lines:
        lines = ['#include "engine/%s"' % h] if lines is None or not lines else lines
    groups.setdefault((X, tuple(lines)), []).append(r)
os.makedirs(A + '/work/vt', exist_ok=True)
out = open(A + '/work/triage_slots.tsv', 'w'); out.write('address\tdeclaring\tretail_slot\tbase_slot\tentry\tverdict\n')
for n, ((X, lines), rs) in enumerate(groups.items()):
    tu = A + '/work/vt/g%03d.cpp' % n
    open(tu, 'w').write('\n'.join(lines) + '\nstruct Z483 : %s { };\nvoid z483(Z483* p) { delete p; }\n' % X)
    p = subprocess.run(['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-w',
                        '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-isystem', S + '/wine/vc71/include', '-Xclang', '-fdump-vtable-layouts',
                        '-S', '-emit-llvm', '-o', '/dev/null', tu], capture_output=True, text=True, timeout=300)
    txt = p.stdout + p.stderr
    m = re.search(r"^VFTable for '[^\n]*?Z483' \(\d+ entries\)\.\n((?:\s+\d+ \|[^\n]*\n)+)", txt, re.M)
    slots = {}
    if m:
        for l in m.group(1).splitlines():
            mm = re.match(r'\s+(\d+) \| (.*)', l)
            if mm: slots[int(mm.group(1)) - 1] = mm.group(2)
    open(A + '/work/vt/g%03d.slots' % n, 'w').write(''.join('%d\t%s\n' % kv for kv in sorted(slots.items())) or ('NO_TABLE\n' + txt[:3000]))
    for r in rs:
        M = r['method']; rs_ = [int(x.rsplit(':', 1)[1]) for x in r['retail_slots'].split(';') if ':' in x]
        hit = [(i, e) for i, e in slots.items() if re.search(r'::%s\(' % re.escape(M), e)]
        if not slots: v, bs, e = 'NO_TABLE(clang %s)' % ('error' if p.returncode else 'no-dump'), '', ''
        elif not hit: v, bs, e = 'NOT_IN_TABLE', '', ''
        else:
            bs = ','.join(str(i) for i, _ in hit); e = hit[0][1]
            v = 'MATCH' if any(i in rs_ for i, _ in hit) else 'MISMATCH'
        out.write('%s\t%s\t%s\t%s\t%s\t%s\n' % (r['address'], X, ','.join(map(str, rs_)), bs, e, v + ' g%03d' % n))
out.close(); open(A + '/work/slots483.done', 'w').write('done\n')
