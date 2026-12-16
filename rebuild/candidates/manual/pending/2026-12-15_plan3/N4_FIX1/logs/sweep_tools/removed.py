# removed.py <lands.txt> <out.tsv> : per land commit (parent -> commit), the symbols that lose their last address (orphan_check.addrs on both
# sides: self_symbols last line per address + reloc_bindings targets, ?A0x normalised), then which of them still have none at the tip.
import sys, subprocess, re, csv, io, collections
NA = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)
def show(rev, p): return subprocess.run(['git', 'show', f'{rev}:{p}'], capture_output=True, text=True, errors='replace').stdout
def addrs(rev):
    m = collections.defaultdict(set); wit = collections.defaultdict(set); last = {}
    for l in show(rev, 'rebuild/oracles/self_symbols.tsv').splitlines():
        q = l.split('\t')
        if len(q) > 1 and q[0] != 'address' and q[1]: last[q[0].lower()] = q[1]
    for a, s in last.items(): m[NA(s)].add(a)
    for r in csv.DictReader(io.StringIO(show(rev, 'rebuild/oracles/reloc_bindings.tsv')), delimiter='\t', quoting=csv.QUOTE_NONE):
        if r.get('symbol') and r.get('target'):
            m[NA(r['symbol'])].add(r['target'].lower()); wit[NA(r['symbol'])].add((r.get('address') or r.get('witness') or '').lower())
    return m, wit
tip, _ = addrs('HEAD')
out = open(sys.argv[2], 'w'); out.write('commit\tkit\tsymbol\told_addresses\told_witnesses\tat_tip\n'); n = 0
for l in open(sys.argv[1]):
    h, p, s = l.rstrip('\n').split('|', 2); kit = (re.search(r'PLAN3 kit ([A-Za-z0-9_]+)', s) or [None, '?'])[1]
    a, aw = addrs(p); b, _ = addrs(h)
    for sym in sorted(x for x in a if a[x] and not b.get(x)):
        at = ','.join(sorted(tip.get(sym, ()))) or 'NONE'; n += 1
        out.write(f'{h}\t{kit}\t{sym}\t{",".join(sorted(a[sym]))}\t{",".join(sorted(aw.get(sym, ())))}\t{at}\n')
print(n, 'removed (commit, symbol) pairs')
