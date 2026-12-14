# gen_payload.py PASS33_DIR REPO EXE OUTDIR [addr...] : payload.json + oracle.tsv for the Codex pass 33 return (read-only on everything but OUTDIR).
# Rows come from SELECTION.tsv (the selected source = `source`, the selected test = `driver`), never from a glob of rows/<addr>/.
# Extent = STATUS.tsv true_extent. Name / module = the catalog or manifest (never Codex's). Flags = the source's own // Flags: line.
import sys, os, re, json, struct, csv
X, R, EXE, OUT = sys.argv[1:5]; want = set(a.lower() for a in sys.argv[5:])
os.makedirs(OUT, exist_ok=True)
pe = open(EXE, 'rb').read()
lfanew = struct.unpack_from('<I', pe, 0x3c)[0]; nsec = struct.unpack_from('<H', pe, lfanew + 6)[0]; osz = struct.unpack_from('<H', pe, lfanew + 20)[0]
ib = struct.unpack_from('<I', pe, lfanew + 24 + 28)[0]; secs = []
for i in range(nsec):
    o = lfanew + 24 + osz + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', pe, o + 8); secs.append((va, max(vs, rs), rp, rs))
def cut(addr, n):
    rva = addr - ib
    for va, sz, rp, rs in secs:
        if va <= rva < va + sz: return pe[rp + rva - va: rp + rva - va + n]
    raise ValueError(hex(addr))
ps = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
fn = {r['address'].lower().replace('0x', ''): (r['name'], r['module']) for r in csv.DictReader(open(R + '/rebuild/manifest/functions.tsv', encoding='utf-8-sig'), delimiter='\t') if r.get('address')}
cat = {}
for l in open(R + '/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q = l.split('\t'); cat[q[0].lower()] = q
st = {r['address'].lower(): r for r in csv.DictReader(open(X + '/STATUS.tsv', encoding='utf-8'), delimiter='\t')}
BASE = ['/O2', '/Oy', '/W3']
auth = []; orc = ['address\tname\tlength\tbytes']; notes = []
def safe(p):
    p = os.path.normpath(p); assert not p.startswith('..') and not os.path.isabs(p), p; return X + '/' + p
for r in csv.DictReader(open(X + '/SELECTION.tsv', encoding='utf-8'), delimiter='\t'):
    a = r['address'].lower()
    if want and a not in want: continue
    s = open(safe(r['source']), encoding='utf-8', errors='replace').read()
    t = open(safe(r['driver']), encoding='utf-8', errors='replace').read() if r['driver'] else ''
    m = re.search(r'^//[ \t]*Leaf:[ \t]*(\S+)', s, re.M); leaf = m.group(1) if m else ''
    m = re.search(r'^//[ \t]*Flags:[ \t]*(.*)$', s, re.M); fl = [f for f in (m.group(1).split() if m else []) if f.startswith('/')]
    extra = [f for f in fl if f not in BASE]
    name = cat[a][1] if a in cat else fn.get(a, ('sub_' + a, '_global'))[0]
    mod, leafname = name.rsplit('::', 1) if '::' in name else ('_global', name)
    if a in fn and fn[a][1] not in ('', '_gapscan', '_unattributed', '_global'): mod = fn[a][1]
    pm = re.search(r'(' + a + r'_TEST PASS)', t, re.I); patt = pm.group(1) if pm else f'{a}_TEST PASS'
    e = dict(address=a, module=ent.get(a, {}).get('Module', mod), name=leafname, source_cpp=s, test_cpp=t, pass_pattern=patt, leaf=leaf)
    if extra: e['flags'] = extra
    if ent.get(a, {}).get('Compiler'): e['compiler'] = ent[a]['Compiler']
    fo = re.search(r'funclet block offset (0x[0-9a-fA-F]+|\d+)', s)
    if fo and 'Unwind' in name: e['funclet_offset'] = int(fo.group(1), 0)
    try: n = int(st[a]['true_extent'])
    except Exception: n = int(cat[a][2]) if a in cat else 0
    b = cut(int(a, 16), n).hex()
    catlen = int(cat[a][2]) if a in cat else -1
    incs = re.findall(r'#include\s+"([^"]+)"', s) + re.findall(r'#include\s+"([^"]+)"', t)
    odd = sorted(set(i for i in incs if not re.match(r'(engine|libpk|stlport|boost|fable_|rebuild_|\.\./src/compiled/)', i)))
    notes.append('\t'.join([a, st.get(a, {}).get('set', ''), r['state'], str(n), str(catlen), 'Y' if a in ent else '-', 'T' if t else '-', ' '.join(fl), ' '.join(odd), r['source'], r['driver']]))
    auth.append(e); orc.append('\t'.join([a, name, str(n), b]))
json.dump({'result': {'authored': auth}}, open(OUT + '/payload.json', 'w'))
open(OUT + '/oracle.tsv', 'w').write('\n'.join(orc) + '\n')
open(OUT + '/rows_info.tsv', 'w').write('address\tset\tcodex_state\tlen\tcatlen\tlanded_entry\ttest\tflags\tother_includes\tsource\tdriver\n' + '\n'.join(notes) + '\n')
print(len(auth), 'rows')
