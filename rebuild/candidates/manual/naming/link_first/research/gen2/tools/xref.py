#!/usr/bin/env python3
"""xref.py TDIR : Q1 ruling (35870614a5). For every Q row of the CDefPointer / CIVCountedPointer families (keys Release / dtor / Reset),
scan raw retail .text for E8 / E9 rel32 references to the address and bucket them: call vs jmp, from an unwind funclet or not.
Unwind funclets = the action addresses of every C++ EH FuncInfo (magic 0x19930520..22) reached from a handler stub
`mov eax, FuncInfo ; jmp ___CxxFrameHandler`; a reference site belongs to a funclet when it lies in [action, action + 0x40) with no
function start or other action between. The funclet's parent = the function whose code pushes that handler stub.
Writes TDIR/XREF.tsv and prints the bucket counts."""
import os, sys, csv, json, struct, bisect, collections, pickle, re
S = os.environ['S']; W = os.environ['W']; TD = sys.argv[1]
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE']); T = R.text; tlo = R.tlo
trk = json.load(open(S + '/census/out/trk/real.json'))
idx = pickle.load(open(os.environ.get('IDX', S + '/gen1/idx_new/idx.pkl'), 'rb')); ss = idx['ss']
def u32(va):
    for lo, n, data, nm in R.secs:
        if lo <= va < lo + len(data) - 3: return struct.unpack_from('<I', data, va - lo)[0]
    return None
# handler stubs: B8 imm32 (FuncInfo) E9 rel32 ; FuncInfo magic check
stubs = {}
i = T.find(b'\xB8')
while i != -1 and i + 10 <= len(T):
    if T[i + 5] == 0xE9:
        fi = struct.unpack_from('<I', T, i + 1)[0]; mg = u32(fi)
        if mg is not None and 0x19930520 <= mg <= 0x19930522: stubs[tlo + i] = fi
    i = T.find(b'\xB8', i + 1)
actions = {}                      # funclet start -> handler stub
for st, fi in stubs.items():
    nmax = u32(fi + 4); um = u32(fi + 8)
    if not nmax or not um or nmax > 4096: continue
    for k in range(nmax):
        act = u32(um + 8 * k + 4)
        if act and R.tlo <= act < R.thi: actions[act] = st
acts = sorted(actions)
# who pushes each stub (68 imm32 / mov imm32 anywhere in .text): the parent function
pushers = collections.defaultdict(set)
want_st = set(stubs)
for j in range(len(T) - 4):
    v = struct.unpack_from('<I', T, j)[0]
    if v in want_st:
        k = bisect.bisect_right(ss, tlo + j) - 1
        if k >= 0: pushers[v].add(ss[k])
def funclet_of(site):
    k = bisect.bisect_right(acts, site) - 1
    if k < 0: return None
    f = acts[k]
    if site - f >= 0x40: return None
    s = bisect.bisect_right(ss, site) - 1
    if s >= 0 and f < ss[s] <= site and ss[s] not in actions: return None
    return f
print('handler stubs', len(stubs), 'funclets', len(acts), flush=True)
rows = [r for r in csv.DictReader(open(TD + '/CLASSES.tsv'), delimiter='\t') if r['class'] == 'Q']
want = {int(r['address'], 16) for r in rows}
refs = collections.defaultdict(list)
for j in range(len(T) - 4):
    b = T[j]
    if b == 0xE8 or b == 0xE9:
        tg = (tlo + j + 5 + struct.unpack_from('<i', T, j + 1)[0]) & 0xffffffff
        if tg in want: refs[tg].append((tlo + j, 'call' if b == 0xE8 else 'jmp'))
def nm(a):
    v = trk.get('%08x' % a, {}); return v.get('status', ''), v.get('self_leaf', '')
out = []; c = collections.Counter()
for r in rows:
    A = int(r['address'], 16); rs = refs.get(A, []); kinds = collections.Counter(); parents = set()
    for site, k in rs:
        f = funclet_of(site)
        if f is not None:
            kinds['funclet_' + k] += 1
            for p in pushers.get(actions[f], ()): parents.add(p)
        else: kinds['code_' + k] += 1
    if not rs: bucket = 'unreferenced'
    elif all(k.startswith('funclet') for k in kinds): bucket = 'funclet_only'
    elif not any(k.startswith('funclet') for k in kinds): bucket = 'code_only'
    else: bucket = 'mixed'
    c[(r['self'][:40], bucket)] += 1
    out.append((r['address'], r['self'], r['sub'], bucket, ' '.join('%s=%d' % kv for kv in sorted(kinds.items())),
                ' ; '.join('%08x %s %s' % ((p,) + nm(p)) for p in sorted(parents))[:600], ' '.join('%08x:%s' % (s, k) for s, k in rs[:8])))
with open(TD + '/XREF.tsv', 'w') as f:
    f.write('address\tself\tsub\tbucket\tkinds\tfunclet_parents\tsites\n')
    for x in out: f.write('\t'.join(x) + '\n')
for k, v in sorted(c.items()): print(v, k)
