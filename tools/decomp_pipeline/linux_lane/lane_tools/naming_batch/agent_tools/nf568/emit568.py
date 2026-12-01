#!/usr/bin/env python3
"""emit568.py <obj> <addr> <leaf> <symbol>: reloc_identity.check pairs of a landed row's HEAD object; prints the (symbol, target) pairs
whose symbol is <symbol> (does the object still emit the old spelling at a site resolving to the target?)."""
import sys, os, csv
R = '/home/user/FableDecomp'; sys.path.insert(0, R + '/tools/decomp_pipeline'); os.chdir(R)
import reloc_identity as RI
o, a, leaf, sym = sys.argv[1:5]
csv.field_size_limit(10**9)
cat = {r['address'].lower().replace('0x', ''): r for r in csv.DictReader(open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8-sig'), delimiter='\t')}
retail = bytes.fromhex(cat[a]['bytes'])
while retail and retail[-1] in (0xCC,): retail = retail[:-1]
hard, warn, pairs = RI.check(R, os.environ.get('FABLE_OBJDUMP', 'objdump'), o, leaf, a, retail)
hits = sorted({(s, '%08x' % t) for _, _, s, t in pairs if s == sym})
print(a, 'HARD' if hard else 'ok', len(pairs), 'pairs;', 'EMITS' if hits else 'NO', ' '.join('%s->%s' % h for h in hits))
