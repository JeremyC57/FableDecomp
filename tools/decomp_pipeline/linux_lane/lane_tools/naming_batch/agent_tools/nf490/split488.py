#!/usr/bin/env python3
"""split488.py: split NF486's GENERATOR/LAYOUT rows (input/header_rank/ROW_BLOCKERS.tsv, address rows only) by cause, from the needs text
(port484/486's verdict of the row's last probe). -> work/gen_split.tsv (address cause other_classes needs) + counts on stdout.
Causes:
  PLACEHOLDER_USED     R484-4 variant refused: an unused-looking `virtual vNN()` stand-in slot is called by the row code
  CHAIN_BASE_REDEF     CHAIN=1 found the base / derived class itself redefined by the header chain (the row models the base or a class
                       the chain defines; nothing local to drop)
  CHAIN_STD_REDEF      the header chain redefines a std template (vector / pair) the row declares itself, no local definition found
  CHAIN_TYPE_REDEF     another chain redefinition (a non-base type)
  MODEL_SMALLER_BASE   R483_FAIL: sizeof(HEAD model) < sizeof(base) (the row's model covers only part of the base; size a->b grows)
  NAMED_FIELD_DROP     R483_FAIL with equal size: the drop would remove named fields (ParentThing ...) or a pad straddling the base end
  STRADDLE_NO_DROP     R483_FAIL with equal size, no dropped field: a kept field straddles / overlaps the base end
  LAYOUT_GROWS         LAYOUT_FAIL: the derived class grows (by the base's vfptr or tail padding) when derived from the header base
  RENAME_NO_FIELD      RENAME=1: a dropped field the code uses has no base member at its offset
  GEN_CRASH            NO_PROBE list index out of range (generator exception, no probe written)
  UNSPLIT              anything else (needs text is a number or empty: the row's verdict line was lost)"""
import os, re, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rows = []
for l in open(A + '/input/header_rank/ROW_BLOCKERS.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if len(f) >= 3 and re.fullmatch(r'[0-9a-f]{8}', f[0]) and 'GENERATOR' in f[1]: rows.append(f)
def cause(n):
    if 'PLACEHOLDER:' in n and 'used by the row code' in n: return 'PLACEHOLDER_USED'
    if 'list index out of range' in n: return 'GEN_CRASH'
    m = re.search(r'CHAIN: redefinition of (the derived / base class )?(\S+)', n)
    if m:
        if m.group(1): return 'CHAIN_BASE_REDEF'
        return 'CHAIN_STD_REDEF' if m.group(2).rstrip(':') in ('vector', 'pair', 'allocator', 'list', 'map', 'basic_string') else 'CHAIN_TYPE_REDEF'
    m = re.search(r'R483_FAIL size (\d+)->(\d+) drop \[([^\]]*)\]', n)
    if m:
        a, b, d = int(m.group(1)), int(m.group(2)), m.group(3).strip()
        if a < b: return 'MODEL_SMALLER_BASE'
        return 'NAMED_FIELD_DROP' if d else 'STRADDLE_NO_DROP'
    if 'LAYOUT_FAIL size' in n: return 'LAYOUT_GROWS'
    if 'RENAME:' in n: return 'RENAME_NO_FIELD'
    return 'UNSPLIT'
out = ['address\tcause\tother_classes\tneeds']; c = collections.Counter(); single = collections.Counter()
for f in rows:
    k = cause(f[2]); c[k] += 1
    oth = ','.join(x for x in f[1].split(',') if 'GENERATOR' not in x)
    if not oth: single[k] += 1
    out.append('\t'.join([f[0], k, oth, f[2][:300]]))
open(A + '/work/gen_split.tsv', 'w').write('\n'.join(out) + '\n')
print('rows', len(rows))
for k, v in c.most_common(): print('%-20s %3d  (generator the only blocker class: %d)' % (k, v, single[k]))
