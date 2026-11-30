#!/usr/bin/env python3
"""scr521.py <status.tsv> <first order> <last order>: HEAD screen of pool lines (run from the repo root, read only).
Per line: binder source, table line (binder_spelling, target, binder), binder identifier in source, engine includes, engine header of the
target class, T3 col 2/3 hits (binder or target), lock owner, open-claim hits, HP27 stay-off."""
import sys, os, re, glob, subprocess
S = os.environ['S']; st, a0, a1 = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
HP27 = {'0043b570','00442d50','00442e60','00443840','00443930','004446e0','004448a0','0064d3da','006542a4','0043fcf0','00444d90','00444dd0','00444e10','00444e50'}
tab = set()
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) == 3: tab.add((q[0], q[1].lower(), q[2].lower()))
t3 = []
for l in list(open('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv'))[1:]:
    q = l.rstrip('\n').split('\t'); t3.append(((q[1] if len(q)>1 else '') + ' ' + (q[2] if len(q)>2 else '')).lower())
claims = [l.lower() for l in list(open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'))[1:] if l.split('\t')[4:5] and l.split('\t')[4] not in ('done','released') and 'NF521' not in l]
def src(a):
    return sorted(glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp') + glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a.upper()}.cpp'))
def ident(m):
    if m.startswith('??'): return None
    if m.startswith('?'): return m[1:m.find('@')]
    return m.strip('@_').split('@')[0]
def klass(m):
    if m.startswith('??$'): return None
    if m.startswith('??'): r = m[3:]
    elif m.startswith('?'): r = m[m.find('@')+1:]
    else: return None
    j = r.find('@@'); sc = r[:j] if j>=0 else ''
    return sc.split('@')[0] if sc and not sc.startswith('?') else None
for l in list(open(st))[1:]:
    q = l.rstrip('\n').split('\t'); o = int(q[0])
    if o < a0 or o > a1: continue
    tgt, tself, b, bsp = q[1].lower(), q[2], q[3].lower(), q[4]
    f = src(b); body = open(f[0], encoding='utf-8', errors='replace').read() if f else ''
    leaf = (re.search(r'^// Leaf:\s*(\S+)', body, re.M) or [None, '-'])[1]
    idn = ident(bsp); idt = ident(tself)
    inc = ' '.join(re.findall(r'#include\s+"(engine/[^"]+)"', body))
    tk = klass(tself); bk = klass(bsp)
    th = f'rebuild/include/engine/{tk}.h' if tk else ''
    hdr = 'hdr' if th and os.path.exists(th) else '-'
    hdr_inc = 'inc' if tk and f'engine/{tk}.h' in inc else '-'
    local = '-'
    if bk and re.search(r'\b(struct|class)\s+' + re.escape(bk) + r'\b\s*[:{]', body): local = 'local:' + bk
    t3h = [x for x in (b, tgt) if any('0x' + x in s for s in t3)]
    lk = ''
    for x in (b,):
        p = f'{S}/w22/nflocks/{x}/owner'
        if os.path.exists(p): lk = open(p).read().strip()
    ch = [x for x in (b, tgt) if any('0x' + x in s for s in claims)]
    hp = [x for x in (b, tgt) if x in HP27]
    print(o, tgt, b, len(f), 'T' if (bsp, tgt, b) in tab else '-', ('id:%d' % body.count(idn)) if idn else 'id:?', idt and ('tid:%d' % body.count(idt)) or 'tid:?',
          hdr, hdr_inc, local, 't3:' + ','.join(t3h), 'lock:' + (lk or '-'), 'claim:' + ','.join(ch), 'hp27:' + ','.join(hp), leaf, f[0] if f else '-', sep='\t')
