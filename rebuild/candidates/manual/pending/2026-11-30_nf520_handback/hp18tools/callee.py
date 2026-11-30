"""callee.py <out.tsv> <tag> <addr> <len> <obj> <leaf> [<obj2> <leaf2>]: HP10 callee check with reloc_identity.check (data references
included; retail bytes read from FABLE_EXE, never written out). Writes each (symbol, retail target) pair with the target's landed self
(self_symbols.tsv) and tracker status: SELF / ROW / DIFF_AT_LANDED / NO_SELF. With a second object: the pairs are compared (differential,
pairs_same). Repo root, lane env, python3 -I -B."""
import sys, os, csv; csv.field_size_limit(1 << 30)
sys.path.insert(0, 'tools/decomp_pipeline'); import reloc_identity as RI
out, tag, addr, n = sys.argv[1:5]; objs = sys.argv[5:]
retail = RI.retail_bytes(os.environ['FABLE_EXE'], int(addr, 16), int(n))
selfs = {}
for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): selfs[r['address'].lower()] = r['symbol']
st = {}
for r in csv.DictReader(open('rebuild/candidates/manual/naming/status/OPEN.tsv'), delimiter='\t'): st[r['target']] = r['status']
res = []
for i in range(0, len(objs), 2):
    hard, warn, pairs = RI.check('/home/user/FableDecomp', os.environ.get('FABLE_OBJDUMP', 'objdump'), objs[i], objs[i + 1], addr, retail)
    res.append((sorted(set((p[2], f'{p[3]:08x}' if isinstance(p[3], int) else str(p[3])) for p in pairs)), hard))
o = open(out, 'a')
for s, t in res[-1][0]:
    me = selfs.get(t.lower(), '')
    v = 'ROW' if t.lower() == addr.lower() else ('SELF' if me == s else ('DIFF_AT_LANDED' if me else 'NO_SELF'))
    o.write(f'{tag}\t{addr}\t{s}\t{t}\t{me or "-"}\t{st.get(t.lower(), "closed")}\t{v}\n')
if len(res) > 1: o.write(f'{tag}\t{addr}\t-\t-\t-\t-\t{"pairs_same" if res[0][0] == res[1][0] else "pairs_differ"} hard_new={len(res[-1][1])}\n')
print(tag, 'pairs', len(res[-1][0]), 'hard', res[-1][1][:2], 'same' if len(res) > 1 and res[0][0] == res[1][0] else '')
