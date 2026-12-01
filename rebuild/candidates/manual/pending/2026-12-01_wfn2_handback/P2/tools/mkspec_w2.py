#!/usr/bin/env python3
"""mkspec_w2.py <batch>: trk_sandbox25 spec for a run dir: one unit per rows.txt address (src = rows/<a>.cpp, relpairs from g569's
evidence/callee/<a>_{head,new}.tsv, head/new self from HEADLEAF.tsv / the row's Leaf), relabels from CATALOG.tsv `name` lines,
table_add_file = the batch's HAND_TABLE_CHANGES add / rewitness lines (symbol, target, witness)."""
import sys, json, re, os
W = '/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfn2/P2'; b = sys.argv[1]; B = f'{W}/batches/{b}'
hl = dict(l.rstrip('\n').split('\t')[:2] for l in open(W + '/work/HEADLEAF.tsv'))
# reloc_identity.SKIP_PREFIXES (line 33): the landing's pair extraction (line 215) never records literal / data-section symbols.
SKIP = ("$SG", "??_C", ".rdata", ".data", ".bss", "$L", ".text", "__real", "__xmm", "$T", "__ehhandler", "__unwindfunclet")
def rp(f): return [[q[1], q[0]] for q in (l.rstrip('\n').split('\t') for l in open(f)) if len(q) > 1 and re.match(r'^[0-9a-f]{8}$', q[0]) and not q[1].startswith(SKIP)]
units = []
for a in [l.strip() for l in open(B + '/rows.txt') if l.strip()]:
    src = f'{B}/rows/{a}.cpp'; leaf = re.search(r'^// Leaf:\s*(\S+)', open(src).read(), re.M).group(1)
    units.append({'addr': a, 'src': src, 'relpairs_old': rp(f'{B}/evidence/callee/{a}_head.tsv'), 'relpairs_new': rp(f'{B}/evidence/callee/{a}_new.tsv'),
                  'head_symbol': hl[a], 'new_symbol': leaf})
spec = {'units': units}
if os.path.exists(B + '/CATALOG.tsv'):
    spec['relabel'] = [[q[0], q[2]] for q in (l.rstrip('\n').split('\t') for l in open(B + '/CATALOG.tsv').read().splitlines()[1:]) if q[1] == 'name']
h = B + '/HAND_TABLE_CHANGES.tsv'
if os.path.exists(h):
    adds = [q for q in (l.rstrip('\n').split('\t') for l in open(h).read().splitlines()[1:]) if q[0] in ('add', 'rewitness')]
    if adds:
        tf = f'{W}/tracker/{b}_table_add.tsv'; open(tf, 'w').write('symbol\ttarget\twitness\n' + ''.join(f'{q[1]}\t{q[2]}\t{q[3]}\n' for q in adds))
        spec['table_add_file'] = tf
json.dump(spec, open(f'{W}/tracker/{b}_spec.json', 'w'), indent=1); print('units', len(units), 'relabel', len(spec.get('relabel', [])), 'table_add', 'table_add_file' in spec)
