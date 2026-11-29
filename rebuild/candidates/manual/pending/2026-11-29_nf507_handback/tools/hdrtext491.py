#!/usr/bin/env python3
"""hdrtext491.py <rank rows.tsv> <hdrdecl.tsv> <out.tsv>: text screen for hdrdecl491s UNKNOWN_CAP rows (too many includers to parse).
For each header under rebuild/include naming the identifier, every `<identifier> (` occurrence's parameter list is cut (paren matching) and
compared with the OLD self's demangled parameters at the row's differing positions (rank489 diffs: `p<k>: OLD -> NEW`; `ret` positions
compare the text before the identifier). A declaration with the same parameter count whose differing positions spell the OLD type
(class keys, const placement, spaces and the parameter name normalised) is SUSPECT (the header may declare the old signature); none is
TEXT_CLEAN. Writes <out.tsv>: address verdict detail. A screen, not a proof: SUSPECT rows stay held."""
import sys, os, re, csv, collections
R = '/home/user/FableDecomp'; INC = R + '/rebuild/include/'
rk, hd, out = sys.argv[1:4]
rows = {r['address']: r for r in csv.DictReader(open(rk), delimiter='\t')}
todo = [r['address'] for r in csv.DictReader(open(hd), delimiter='\t') if r['verdict'] == 'UNKNOWN_CAP']
def ident(s):
    m = re.match(r'\?([A-Za-z_]\w*)@', s); return m.group(1) if m else None
def norm(t):
    t = re.sub(r'\b(class|struct|union|enum)\s+', '', t); t = re.sub(r'=.*$', '', t).strip()
    c = len(re.findall(r'\bconst\b', t)); t = re.sub(r'\bconst\b', '', t)
    t = re.sub(r'\s+', ' ', t).strip(); t = re.sub(r'\s*([*&])\s*', r'\1', t)
    m = re.match(r'^(.*?[*&]|.*\s)([A-Za-z_]\w*)$', t)   # drop a trailing parameter name
    if m and m.group(1).strip(): t = m.group(1).strip()
    t = re.sub(r'^.*::', lambda x: x.group(0), t)
    return (t.split('::')[-1] if '<' not in t else t, c)
def split(p):
    o, d, cur = [], 0, ''
    for ch in p:
        if ch in '<(': d += 1
        elif ch in '>)': d -= 1
        if ch == ',' and d == 0: o.append(cur); cur = ''
        else: cur += ch
    if cur.strip(): o.append(cur)
    return [x.strip() for x in o if x.strip() and x.strip() != 'void']
hdrtext = {}
for d, _, fs in os.walk(INC):
    for f in fs:
        if f.endswith(('.h', '.hpp', '.inl')):
            try: hdrtext[os.path.join(d, f)] = open(os.path.join(d, f), encoding='utf-8', errors='replace').read()
            except OSError: pass
res = collections.Counter()
with open(out, 'w') as o:
    o.write('address\tverdict\tdetail\n')
    for a in todo:
        r = rows[a]; idn = ident(r['landed_self'])
        diffs = [d.split(': ', 1) for d in r['diffs'].split(' ; ') if ': ' in d]
        import subprocess
        dm = subprocess.run(['llvm-undname'], input=r['landed_self'] + '\n', capture_output=True, text=True).stdout.split('\n')[1]
        m = re.search(r'\((.*)\)( const)?$', dm); oldp = split(m.group(1)) if m else None
        sus = []
        if not idn or oldp is None: o.write('%s\tSUSPECT\tno identifier / undecorated params\n' % a); res['SUSPECT'] += 1; continue
        w = re.compile(r'(?<![\w.>])' + re.escape(idn) + r'\s*\(')
        for h, tx in hdrtext.items():
            for mm in w.finditer(tx):
                i = mm.end(); d = 1; j = i
                while j < len(tx) and d:
                    d += {'(': 1, ')': -1}.get(tx[j], 0); j += 1
                ps = split(tx[i:j - 1])
                if len(ps) != len(oldp): continue
                ok = True
                for pos, ab in diffs:
                    if pos == 'ret':
                        ln = tx.rfind('\n', 0, mm.start()); pre = tx[ln + 1:mm.start()]
                        if norm(ab.split(' -> ')[0])[0] not in norm(pre.split('::')[0] + ' x')[0]: ok = False
                        continue
                    k = int(pos[1:])
                    if norm(ps[k]) != norm(oldp[k]): ok = False
                if ok: sus.append('%s:%d' % (h[len(INC):], tx.count('\n', 0, mm.start()) + 1))
        v = 'SUSPECT' if sus else 'TEXT_CLEAN'; res[v] += 1
        o.write('%s\t%s\t%s\n' % (a, v, ','.join(sus[:5])))
print(dict(res))
