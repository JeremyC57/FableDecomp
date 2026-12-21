#!/usr/bin/env python3
"""bprobe.py ADDRS.txt OUT.jsonl : FZ2's binder probe (analyze.py) for rows it never covered, at AUTO1_ROOT with fresh objects:
compile the target's HEAD row and every binder row (census bindings), and classify what each binder does with its spelling
(undef = reference only / pickany / strong; ident = bytes equal to retail at the target, relocations masked). Bucket as FZ2:
PID (all copies pick-any identical), PDF (a differing pick-any copy), SDF (a differing strong copy), SID (strong identical), U."""
import sys, os, json
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import tinst3 as T3
coff = T3.coff; work = os.environ.get('AUTO1_WORK', T3.S + '/auto1/work/bprobe'); os.makedirs(work, exist_ok=True)
out = open(sys.argv[2], 'a')
for a in [x.strip() for x in open(sys.argv[1]) if x.strip()]:
    r = dict(addr=a); rec = T3.rec.get(a, {})
    try:
        so = T3.obj_of_row(a, work); s = rec.get('self', '')
        sf = coff.Obj(so).func(s) if so and s else None
        n = len(sf[1]) if sf else None; r['self'] = s; r['n'] = n
        bs = sorted(set(T3.rev.get(a, [])))
        if len(set(b for b, _ in bs)) > int(os.environ.get('AUTO1_MAXB', '20')): r['bucket'] = 'many_binders'; raise StopIteration
        r['b'] = []; ret = T3.exe.read(int(a, 16), n) if n else b''
        for b, x in bs:
            e = dict(b=b, sym=x, same=(x == s)); bo = T3.obj_of_row(b, work)
            if not bo: e['k'] = 'noobj'
            else:
                o = coff.Obj(bo); f = o.func(x)
                if f is None: e['k'] = 'undef' if x in o.undef else 'absent'
                else:
                    sel, raw, rels = f; e['k'] = 'strong' if sel in (0, 1) else 'pickany'; e['nb'] = len(raw)
                    e['ident'] = bool(n) and len(raw) == n and coff.mask(raw, rels) == coff.mask(ret, rels)
            r['b'].append(e)
        cp = [e for e in r['b'] if e['k'] in ('strong', 'pickany') and not e['same']]
        if not cp: r['bucket'] = 'U'
        elif any(e['k'] == 'strong' and not e['ident'] for e in cp): r['bucket'] = 'SDF'
        elif any(e['k'] == 'pickany' and not e['ident'] for e in cp): r['bucket'] = 'PDF'
        elif any(e['k'] == 'strong' for e in cp): r['bucket'] = 'SID'
        else: r['bucket'] = 'PID'
    except StopIteration: pass
    except Exception as ex: r['exc'] = repr(ex)[:200]
    out.write(json.dumps(r) + '\n'); out.flush(); print(a, r.get('bucket'), r.get('exc', ''), flush=True)
