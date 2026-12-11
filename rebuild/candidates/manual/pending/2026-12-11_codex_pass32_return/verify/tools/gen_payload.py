# gen_payload.py PASS32_DIR REPO EXE OUTDIR [addr...] : payload.json + oracle.tsv for Codex pass 32 rows (read-only on everything but OUTDIR)
import sys, os, re, json, struct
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
cat = {}
import csv
fn = {r['address'].lower().replace('0x',''): (r['name'], r['module']) for r in csv.DictReader(open(R + '/rebuild/manifest/functions.tsv', encoding='utf-8-sig'), delimiter='\t') if r.get('address')}
for l in open(R + '/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q = l.split('\t'); cat[q[0].lower()] = q
st = {l.split('\t')[0]: l.split('\t') for l in open(X + '/STATUS.tsv').read().splitlines()[1:]}
codex_src = set(os.listdir(X + '/src/compiled')) if os.path.isdir(X + '/src/compiled') else set()
BASE = ['/O2', '/Oy', '/W3']
auth = []; orc = ['address\tname\tlength\tbytes']; notes = []
for l in open(X + '/ROW_INDEX.tsv').read().splitlines()[1:]:
    q = l.split('\t'); a, setn, g, src = q[0], q[1], q[2], q[3]; fx = [f.strip() for f in q[6].split('|') if f.strip()] if len(q) > 6 else []
    if want and a not in want: continue
    s = open(X + '/' + src, encoding='utf-8', errors='replace').read()
    t = open(X + '/' + fx[0], encoding='utf-8', errors='replace').read() if fx else ''
    m = re.search(r'^//[ \t]*Leaf:[ \t]*(\S+)', s, re.M); leaf = m.group(1) if m else ''
    m = re.search(r'^//[ \t]*Flags:[ \t]*(.*)$', s, re.M); fl = [f for f in (m.group(1).split() if m else []) if f.startswith('/')]
    extra = [f for f in fl if f not in BASE]
    name = cat[a][1] if a in cat else fn.get(a, ('sub_' + a, '_global'))[0]
    mod, leafname = name.rsplit('::', 1) if '::' in name else ('_global', name)
    if a in fn and fn[a][1] not in ('', '_gapscan', '_unattributed', '_global'): mod = fn[a][1]
    e = dict(address=a, module=ent.get(a, {}).get('Module', mod), name=leafname, source_cpp=s, test_cpp=t, pass_pattern=f'{a}_TEST PASS', leaf=leaf)
    if extra: e['flags'] = extra
    if ent.get(a, {}).get('Compiler'): e['compiler'] = ent[a]['Compiler']
    fo = re.search(r'funclet block offset (0x[0-9a-fA-F]+|\d+)', s)
    if fo and 'Unwind' in name: e['funclet_offset'] = int(fo.group(1), 0)
    try: n = int(st[a][3])
    except Exception: n = int(cat[a][2]) if a in cat else 0
    b = cut(int(a, 16), n).hex()
    catlen = int(cat[a][2]) if a in cat else -1
    catsame = (a in cat and cat[a][3][:2 * n] == b) if a in cat else None
    incs = re.findall(r'#include\s+"([^"]+)"', s)
    odd = [i for i in incs if not re.match(r'(engine|libpk|stlport|boost|fable_|rebuild_|candidate|\.\./src/compiled/)', i) and '/' in i or i.endswith(('.inl', '.cpp')) and not i.startswith('../src/compiled/')]
    codexinc = [i for i in incs if i.startswith('../src/compiled/') and os.path.basename(i) in codex_src]
    notes.append('\t'.join([a, setn, g, str(n), str(catlen), str(catsame), 'T' if t else '-', ' '.join(fl), ' '.join(odd), ' '.join(codexinc)]))
    auth.append(e); orc.append('\t'.join([a, name, str(n), b]))
json.dump({'result': {'authored': auth}}, open(OUT + '/payload.json', 'w'))
open(OUT + '/oracle.tsv', 'w').write('\n'.join(orc) + '\n')
open(OUT + '/rows_info.tsv', 'w').write('address\tset\tcodex_grade\tlen\tcatlen\tcat_bytes_same\ttest\tflags\todd_includes\tcodex_src_includes\n' + '\n'.join(notes) + '\n')
print(len(auth), 'rows')
