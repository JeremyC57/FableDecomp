#!/usr/bin/env python3
"""AUTO1 openset: join link-first groups 1-3 with a tracker NAMES.tsv and the kit / claim state.
Usage: openset.py NAMES.tsv OUT.tsv
Writes one line per open address (status not done) with kit assignment (queued, paused) and claims.
Reads only scratch + repo files; no PDB names written except the tracker symbol column (scratch only)."""
import sys, os, glob, csv, json
S = os.environ.get('S', '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad')
REPO = '/home/user/FableDecomp'
LF = REPO + '/rebuild/candidates/manual/naming/link_first'
DONE = {'agree_pdb', 'agree_std', 'agree_descriptive', 'generated_linkonly'}
names_path, out_path = sys.argv[1], sys.argv[2]

def norm(a): return a.strip().lower().replace('0x', '').zfill(8)

base = {}
for p in sorted(glob.glob(LF + '/LINK_BREAKING_OPEN.part*.tsv')):
    for r in csv.DictReader(open(p), delimiter='\t'):
        g = r['group'][:1]
        if g in '123':
            base[norm(r['address'])] = (g, r['tags'])
names = {}
for r in csv.DictReader(open(names_path), delimiter='\t'):
    names[norm(r['address'])] = r

# kit assignment: queued (parked) kits, then paused built/planned kits
QUEUED = ['LF22_LIST_1', 'GEN_SO_P1', 'GEN_B04', 'LF21_VECOVF_1', 'GEN_V02', 'GEN_V01', 'PB1_TINST_2', 'GEN_SO_2']
PAUSED = ['GEN_B05', 'LF22_TINST_B1', 'LF22_TINST_X1', 'LF22_RBTREE_1', 'LF22_PUSHHEAP_1',
          'PB1_TOKRESP_2', 'PB1_MAPRESP_1', 'PB1_HDRHOME_2', 'PB1_HDRHOME_3', 'PB1_TINST_1']
kit = {}
def addkit(k, addrs, kind):
    for a in addrs:
        kit.setdefault(a, (k, kind))
def kitaddrs(k):
    d = S + '/codex_review/kits/' + k
    out = set()
    for f in ('SELF_SYMBOLS.tsv', 'EXPECTED_MOVES.tsv'):
        p = d + '/' + f
        if os.path.exists(p):
            for line in open(p):
                x = line.split('\t')[0].strip()
                if x and x != 'address' and all(c in '0123456789abcdefABCDEF' for c in x):
                    out.add(norm(x))
    return out
for k in QUEUED: addkit(k, kitaddrs(k), 'queued')
for k in PAUSED: addkit(k, kitaddrs(k), 'paused')
# never-built paused kits from LF1 tags; G01 from GEN4 rows file
lf1 = {}
for line in open(S + '/p7_inflight/LF1.txt'):
    p = line.split()
    if p: lf1[norm(p[0])] = p[1] if len(p) > 1 else 'LF1'
for a, t in lf1.items():
    if t in ('LF22_TINST_R4B1', 'LF22_RBDEBT_1'): addkit(t, [a], 'paused')
g01 = [norm(x) for x in open(LF + '/agents/state/GEN4/rows_G01.txt') if x.strip()]
addkit('GEN_G01', g01, 'paused')
# claims
claims = {}
for p in glob.glob(S + '/p7_inflight/*.txt'):
    who = os.path.basename(p)[:-4]
    for line in open(p):
        q = line.split()
        if q: claims.setdefault(norm(q[0]), []).append(who + (':' + q[1] if len(q) > 1 else ''))
bucket = {}
for t in json.load(open(S + '/fz2/work/targets.json')):
    bucket[norm(t['addr'])] = t.get('bucket') or ''
w = open(out_path, 'w')
w.write('address\tgroup\tstatus\ttier\ttags\tsymbol\tkit\tkit_kind\tclaims\n')
n = {}
for a in sorted(base):
    g, tags = base[a]
    r = names.get(a)
    st = r['status'] if r else 'missing'
    if st in DONE: continue
    k = kit.get(a, ('', ''))
    w.write('\t'.join([a, g, st, r['tier'] if r else '', tags, r['symbol'] if r else '', k[0], k[1], ','.join(claims.get(a, []))]) + '\n')
    n[(g, k[1])] = n.get((g, k[1]), 0) + 1
w.close()
for x in sorted(n): print(x, n[x])
print('total', sum(n.values()))
