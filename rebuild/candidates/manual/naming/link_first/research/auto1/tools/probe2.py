#!/usr/bin/env python3
"""probe2.py TIER.tsv RESULTS.jsonl OUT.jsonl [ADDR...] : pre-gate screens for generator rows (AUTO1 run 2). For every clean row it
recompiles the saved generated source and records what the stock gate later stops on:
  callees  : every relocation of the new COMDAT -> retail target -> is that spelling already one of the target's tracker spellings
             (BASE.json, the gate's own --dump-rec)? A new spelling on an address outside the kit is the step-8 stop.
  definers : every landed object that defines X (orphan-cache symbol census, as gate step 6b) -> compiled and compared with the new
             COMDAT: SAME / DIFF (referenced or not) / STRONG. DIFF or STRONG is the 6b stop.
  headers  : shared-header warnings of the HEAD text and of the new text (verify_and_land.shared_header_redefinitions): a gained warning
             on a row with no warning at HEAD is refused by the strict regrade of step 4 (HDR_AS_HEAD lists only rows that warn at HEAD).
Reads the repo read-only; every compile runs in its own session with a hard timeout and is killed by group."""
import sys, os, re, json, csv, pickle, hashlib, glob, struct, subprocess, signal, collections
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
os.environ.setdefault('AUTO1_ROOT', '/home/user/FableDecomp'); os.environ.setdefault('AUTO1_IDX', S + '/auto1/work/idx_r40b.pkl')
sys.path.insert(0, S + '/auto1/tools')
import tinst3 as T3
V = T3.V; coff = T3.coff; ent, rec, rev = T3.ent, T3.rec, T3.rev; ROOT = T3.ROOT
WORK = S + '/auto1/work/probe2'; os.makedirs(WORK, exist_ok=True)
CUR = [None]
def _term(*a):
    if CUR[0]:
        try: os.killpg(CUR[0], signal.SIGKILL)
        except Exception: pass
    sys.exit(143)
signal.signal(signal.SIGTERM, _term); signal.signal(signal.SIGINT, _term)
def cc(src, flags_owner, name, tmo=150):
    want, flags = T3.flags_of(flags_owner); V.use_toolset(want); e = V.toolset_env(V.env())
    sp = '%s/%s.cpp' % (WORK, name); open(sp, 'w').write(V.vc71(src)); ob = '%s/%s.obj' % (WORK, name)
    if os.path.exists(ob): os.unlink(ob)
    p = subprocess.Popen(([V.WINE] if V.WINE else []) + [str(V.CL_EXE)] + V.tool_args(['/nologo', '/c'] + flags + ['/Fo' + ob, sp]),
                         stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, stdin=subprocess.DEVNULL, env=e, start_new_session=True)
    CUR[0] = p.pid
    try: rc = p.wait(timeout=tmo)
    except subprocess.TimeoutExpired:
        try: os.killpg(p.pid, signal.SIGKILL)
        except Exception: pass
        p.wait(); rc = 99
    CUR[0] = None; V.use_toolset('')
    try: os.unlink(sp)
    except OSError: pass
    return ob if rc == 0 and os.path.exists(ob) else None
def head_obj(a):
    p = T3.par(a); ob = '%s/%s.head.obj' % (WORK, p)
    if os.path.exists(ob): return ob
    if os.path.exists(ob + '.fail'): return None
    try: src = open(T3.rowpath(p), encoding='utf-8', errors='replace').read()
    except Exception: return None
    o = cc(src, p, p + '.head', 300)
    if not o: open(ob + '.fail', 'w').close()
    return o
# orphan-cache symbol census: symbol -> rows whose HEAD object defines it
def definers_index():
    """symbol -> rows whose object defines it, from the newest orphan-cache entry of each row (the cache key is the gcc-preprocessed
    text + flags, too slow to recompute for 59k rows; the newest entry is the tip's unless the row changed since its last census)"""
    pk = S + '/auto1/work/defidx_r40.pkl'
    if os.path.exists(pk): return pickle.load(open(pk, 'rb'))
    newest = {}
    for de in os.scandir(S + '/orphan_cache'):
        n = de.name
        if not n.endswith('.tsv'): continue
        a = n.split('.')[0]; m = de.stat().st_mtime
        if a not in newest or m > newest[a][0]: newest[a] = (m, de.path)
    idx = collections.defaultdict(set); miss = sum(1 for a in ent if a not in newest)
    for a, (m, f) in newest.items():
        if a not in ent: continue
        for l in open(f, errors='replace'):
            if l.startswith('D\t'):
                s = l[2:].rstrip('\n')
                if s[:1] in '?_@': idx[s].add(a)
    idx = dict(idx); pickle.dump((idx, miss), open(pk, 'wb')); return idx, miss
DEF, MISS = definers_index()
BASE = json.load(open(os.environ.get('BASEJSON', S + '/auto1/work/base_r40.json')))
def spell_of(t):
    r = BASE.get(t)
    if r is None: return None
    out = set()
    for part in (r.get('spellings') or '').split(' || '):
        m = re.match(r'(\S+) \((.*)\)$', part)
        if m: out.add(m.group(1))
    if r.get('self_leaf'): out.add(r['self_leaf'])
    return out
exe = T3.exe
def target(Ta, off, ty):
    b = exe.read(int(Ta, 16) + off, 4)
    if len(b) < 4: return None
    v = struct.unpack('<i', b)[0]
    if ty == 0x14: return '%08x' % ((int(Ta, 16) + off + 4 + v) & 0xffffffff)
    if ty in (6, 7): return '%08x' % (v & 0xffffffff)
    return None
def hdrw(text): return sorted(set(sn for sn, rel in V.shared_header_redefinitions(text)))
def referenced(o, X):
    """is X referenced by a relocation outside its own section and outside .debug$ sections?"""
    if X not in o.defs: return False
    xsec = o.defs[X][0]
    for k, Sx in enumerate(o.secs):
        if k + 1 == xsec or Sx[0].rstrip(b'\0').startswith(b'.debug'): continue
        rel, nrel = Sx[5], Sx[7]
        for j in range(nrel):
            va, si, ty = struct.unpack_from('<IIH', o.d, rel + 10 * j)
            if o.syms.get(si, ('?',))[0] == X: return True
    return False
def probe(Ta, B, X, form, work):
    f = '%s/%s.%s.cpp' % (work, Ta, form); out = dict(T=Ta, X=X, form=form)
    if not os.path.exists(f): out['err'] = 'no source'; return out
    new = open(f, errors='replace').read()
    hp = T3.rowpath(Ta); hsrc = open(hp, errors='replace').read() if hp and os.path.exists(hp) else ''
    out['hdr_head'] = hdrw(hsrc); out['hdr_new'] = hdrw(new)
    ob = cc(new, Ta, Ta + '.' + form)
    if not ob: out['err'] = 'compile'; return out
    o = coff.Obj(ob); fx = o.func(X)
    if not fx: out['err'] = 'not emitted'; return out
    sel, raw, rels = fx; cal = []
    for off, ty, nm in rels:
        if nm == X: continue
        t = target(Ta, off, ty); sp = spell_of(t) if t else None
        cal.append(dict(off=off, sym=nm, t=t, st='nonrec' if sp is None else ('ok' if nm in sp else 'new'), tstat=(BASE.get(t) or {}).get('status', '-') if t else '-'))
    out['callees'] = cal
    # other externals the new object defines (no-home copies): name + whether the leaf references them
    out['defs_extra'] = [s for s in o.defs if s != X and '?A0x' not in s and not s.startswith('??_C@') and not s.startswith('$') and not s.startswith('.')][:40]
    dl = []
    for D in sorted(DEF.get(X, ())):
        if D == Ta: continue
        if T3.par(D) == T3.par(Ta): continue
        ho = head_obj(D)
        if not ho: dl.append(dict(D=D, v='NOOBJ')); continue
        do = coff.Obj(ho); df = do.func(X)
        if not df: dl.append(dict(D=D, v='NODEF')); continue
        if df[0] != 2 and sel == 2: v = 'STRONG' if df[0] in (0, 1) else 'SEL%d' % df[0]
        else: v = 'SAME' if (df[1] == raw and df[2] == rels) else 'DIFF'
        dl.append(dict(D=D, v=v, ref=referenced(do, X), binder=any(b == D for b, s_ in rev.get(Ta, []))))
    out['definers'] = dl
    try: os.unlink(ob)
    except OSError: pass
    return out
if __name__ == '__main__':
    tiers = {r['address']: r for r in csv.DictReader(open(sys.argv[1]), delimiter='\t')}
    res = {}
    for l in open(sys.argv[2]):
        r = json.loads(l); res[r['T']] = r
    only = set(sys.argv[4:])
    done = set(json.loads(l)['T'] for l in open(sys.argv[3])) if os.path.exists(sys.argv[3]) else set()
    w = open(sys.argv[3], 'a')
    PRI = {'A': 0, 'A_local': 1, 'B': 2, 'C': 3, 'D': 4, 'C_multi': 5, 'X2': 6, 'O': 7}
    for a, t in sorted(tiers.items(), key=lambda kv: (PRI.get(kv[1]['tier'], 9), kv[0])):
        if only and a not in only: continue
        if a in done or t['clean'] != 'y' or t['tier'] in ('S',): continue
        r = res.get(a) or {}
        try: o = probe(a, t['binder'], t['X'], t['form'], r.get('work', S + '/auto1/work/tinst3'))
        except Exception as ex: o = dict(T=a, err='EXC ' + repr(ex)[:200])
        o['tier'] = t['tier']; w.write(json.dumps(o) + '\n'); w.flush()
        print(a, t['tier'], o.get('err', ''), sum(1 for c in o.get('callees', []) if c['st'] == 'new'), [d['v'] for d in o.get('definers', [])], flush=True)
