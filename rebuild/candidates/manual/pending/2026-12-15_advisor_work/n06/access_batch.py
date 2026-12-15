#!/usr/bin/env python3
"""access_batch.py OPEN.tsv OUTDIR : naming step 3 screen + respell for split_fixable T1 `access` lines (tracker OPEN.tsv).

For each target whose PDB spelling P differs from a binder spelling X only in the access / const / static letters after `@@`
(Q -> A/I private/protected, QAE -> QBE const, SI -> CI private static, and combinations; never U/E/M virtual changes),
find every binder row by object truth (census cache pairs at the worktree), edit the declaration in the binder's own source
(the member must be declared in that source, inside `class <Cls>`), recompile with cc.py, and keep the edit only when
objeq_rename (HEAD object v new, map X -> P) passes and the new object binds P. Writes OUTDIR/RESULTS.tsv; edits stay in the worktree.
"""
import sys, os, re, subprocess, csv, hashlib, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pairs import pairs, catalog, S, WT
OPEN, OUT = sys.argv[1:3]
os.makedirs(OUT + '/obj', exist_ok=True)
LT = WT + '/tools/decomp_pipeline/linux_lane/lane_tools'
env = dict(os.environ, FABLE_ROOT=WT, W=WT)
ACC = re.compile(r'^\?(\w+)@((?:\w+@)+)@([A-Z])([A-E]?)(.*)$')
LET = {'A': ('private', False, False), 'B': ('private', False, True), 'C': ('private', True, False),
       'I': ('protected', False, False), 'J': ('protected', False, True), 'K': ('protected', True, False),
       'Q': ('public', False, False), 'R': ('public', False, True), 'S': ('public', True, False)}   # (access, static, far)
def parse(sym):
    m = ACC.match(sym)
    if not m: return None
    name, scope, acc, cv, rest = m.groups()
    if acc not in LET: return None   # virtual (U/E/M) or other: not this batch
    return name, scope, acc, cv, rest
rows = [r for r in csv.DictReader(open(OPEN), delimiter='\t') if r['status'] == 'split_fixable' and r['tier'] == 'T1' and r['fix'] == 'access']
ent = catalog()
P_, miss = pairs()
bind = collections.defaultdict(set)
for a, v in P_.items():
    if '#' in a: continue
    for s, t in v: bind[(s, t)].add(a)
def flags_of(a):
    fl = ent[a].get('CompilerFlags', '').split()
    return [f for f in fl if f not in ('/O2', '/Oy', '/W3')]
def cc(src, obj, a):
    r = subprocess.run(['python3', '-I', LT + '/c32x/fx/cc.py', src, obj] + flags_of(a), capture_output=True, text=True, env=env)
    return r.returncode == 0 and os.path.exists(obj)
res = open(OUT + '/RESULTS.tsv', 'w'); res.write('target\tbinder\told\tnew\tresult\tdetail\n')
for r in rows:
    t = r['target']; P = r['pdb_spelling']
    others = [s.split(' (')[0] for s in r['spellings'].split(' || ') if s.split(' (')[0] != P]
    pp = parse(P)
    for X in others:
        px = parse(X)
        bs = sorted(bind.get((X, t), ()))
        if not pp or not px or pp[0] != px[0] or pp[1] != px[1] or pp[4] != px[4]:
            for b in bs or ['-']: res.write(f'{t}\t{b}\t{X}\t{P}\tSKIP\tnot an access/const-only difference\n')
            continue
        for b in bs:
            if b not in ent: res.write(f'{t}\t{b}\t{X}\t{P}\tSKIP\tno catalog row\n'); continue
            src = WT + '/rebuild/src/compiled/' + ent[b]['Source']
            txt = open(src, newline='').read()
            name = pp[0]; cls = pp[1].split('@')[0]
            # the declaration: a line inside the source with `name(` ending in `);` (declaration only, no body)
            # class bodies of `cls` in this source (brace matched)
            regions = []
            for cm in re.finditer(r'\b(class|struct)\s+' + re.escape(cls) + r'\b[^;{]*\{', txt):
                i = cm.end(); d = 1
                while i < len(txt) and d:
                    d += {'{': 1, '}': -1}.get(txt[i], 0); i += 1
                regions.append((cm.end(), i))
            decl = [m for m in re.finditer(r'^([ \t]*)([^\n;{}]*?\b' + re.escape(name) + r'\s*\([^;{}]*\))(\s*const)?\s*;([^\n]*)$', txt, re.M)
                    if any(a0 <= m.start() < a1 for a0, a1 in regions)]
            if len(decl) != 1: res.write(f'{t}\t{b}\t{X}\t{P}\tSKIP\t{len(decl)} declarations of {name} in a local class {cls}\n'); continue
            m = decl[0]
            na, nstat, _ = LET[pp[2]]; oa, ostat, _ = LET[px[2]]
            if nstat != ostat: res.write(f'{t}\t{b}\t{X}\t{P}\tSKIP\tstatic differs\n'); continue
            body = m.group(2); isconst = bool(m.group(3))
            wantconst = pp[3] in ('B', 'D'); hadconst = px[3] in ('B', 'D')
            if hadconst != isconst: res.write(f'{t}\t{b}\t{X}\t{P}\tSKIP\tconst parse mismatch\n'); continue
            newdecl = body + (' const' if wantconst else '') + ';'
            if na != oa:
                newdecl = f'{na}: {newdecl} public:'   # local models are `{{ public:` classes; the declaration keeps its own line
            note = f'   // naming step 3: {P} (PDB access/const)'
            line = m.group(1) + newdecl + m.group(4) + ('' if 'naming step 3' in m.group(4) else note)
            new = txt[:m.start()] + line + txt[m.end():]
            hobj = f'{OUT}/obj/{b}.head.obj'; nobj = f'{OUT}/obj/{b}.new.obj'
            if not os.path.exists(hobj):
                if not cc(src, hobj, b): res.write(f'{t}\t{b}\t{X}\t{P}\tSKIP\tHEAD compile failed\n'); continue
            open(src, 'w', newline='').write(new)
            ok = cc(src, nobj, b)
            detail = ''
            if ok:
                mp = f'{OUT}/obj/{b}.{t}.map'; open(mp, 'w').write(f'old\tnew\n{X}\t{P}\n')
                q = subprocess.run(['python3', S + '/names/objeq_rename.py', hobj, nobj, mp], capture_output=True, text=True)
                ok = q.returncode == 0; detail = q.stdout.strip().splitlines()[-1] if q.stdout.strip() else q.stderr[-200:]
            else: detail = 'compile failed'
            if ok:
                os.replace(nobj, hobj)   # the next edit of this binder compares against this state
                res.write(f'{t}\t{b}\t{X}\t{P}\tOK\t{detail}\n')
            else:
                open(src, 'w', newline='').write(txt); res.write(f'{t}\t{b}\t{X}\t{P}\tFAIL\t{detail}\n')
            res.flush()
res.close()
