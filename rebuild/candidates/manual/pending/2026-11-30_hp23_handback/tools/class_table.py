#!/usr/bin/env python3
"""class_table.py <out.tsv>: package 3 / 9 made-up-class rows (NF498 SCREEN_BE screens self_madeup + class_move) grouped by the real
class (the scope of the PDB spelling), largest first: count, screens, whether rebuild/include/engine/<Class>.h exists, how many of
the group's addresses that header names (`0x<ADDR>`), how many sit in a live T3 line, and the stand-in self classes seen."""
import sys, csv, re, os, collections
P = 'rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'
rows = [r for r in csv.DictReader(open(P), delimiter='\t') if r['screen'] in ('self_madeup', 'class_move')]
t3 = open('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8', errors='replace').read().lower()
def scope(s):
    if s.startswith('??_'): m = re.match(r'\?\?_[0-9A-Z]([A-Za-z_]\w*(?:@\w+)*?)@@', s)
    elif s.startswith('??'): m = re.match(r'\?\?[0-9A-Z](\S+?)@@', s)
    else: m = re.match(r'\?[^@]+@(\S+?)@@', s)
    return m.group(1) if m else '?'
g = collections.defaultdict(list)
for r in rows: g[scope(r['target_symbol'])].append(r)
with open(sys.argv[1], 'w') as o:
    o.write('class\tcount\tscreens\theader\taddrs_named_in_header\tin_t3\tself_classes\n')
    for k, v in sorted(g.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        cls = k.split('@')[0]; h = f'rebuild/include/engine/{cls}.h'; ht = open(h, errors='replace').read().upper() if os.path.exists(h) else ''
        named = sum(1 for r in v if ht and ('0X' + r['target'].upper()) in ht)
        int3 = sum(1 for r in v if r['target'] in t3)
        sc = collections.Counter(r['klass'] for r in v)
        o.write(f"{k}\t{len(v)}\t{','.join(sorted(set(r['screen'] for r in v)))}\t{'yes' if ht else 'no'}\t{named}\t{int3}\t{';'.join(f'{a}:{n}' for a, n in sc.most_common(4))}\n")
print(len(rows), len(g))
