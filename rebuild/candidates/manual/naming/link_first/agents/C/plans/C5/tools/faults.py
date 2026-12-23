#!/usr/bin/env python3
"""faults.py: deliberate mistakes for renames.py, plan_rows.py and assemble.py. Each runs in a copy of the inputs (tmp/flt); a fault counts as noticed when the output changes at that place or the tool stops."""
import csv, os, random, re, shutil, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); random.seed(5)
S = os.environ['S']; R = S + '/research/C5'; F = R + '/tmp/flt'; tools = R + '/tools'
def fresh():
    shutil.rmtree(F, ignore_errors=True); os.makedirs(F + '/research/C5/tmp')
    for d in os.listdir(S):
        if d != 'research': os.symlink(S + '/' + d, F + '/' + d)
    for x in os.listdir(R + '/tmp'):
        if x not in ('flt', 'new', 'obj'): os.symlink(R + '/tmp/' + x, F + '/research/C5/tmp/' + x)
    for x in ('blocks', 'tools', 'VT_ACCEPT_LINES.tsv', 'DESCRIPTIVE_NAMES.tsv'): os.symlink(R + '/' + x, F + '/research/C5/' + x)
def put(name, text): p = F + '/research/C5/tmp/' + name; os.path.lexists(p) and os.remove(p); open(p, 'w').write(text)
def run(tool, *a, env=None): r = subprocess.run([sys.executable, tools + '/' + tool, *a], capture_output=True, text=True, env=dict(os.environ, S=F, **(env or {}))); return r.returncode, r.stdout, r.stderr
def lines(n): return open(R + '/tmp/' + n).read().split('\n')
def out(n): p = F + '/research/C5/tmp/' + n; return open(p).read()
ok = {}
def renames():
    L = lines('SLOTTAB.tsv'); base = {l.split('\t')[0]: l for l in lines('RENAMES.tsv')[1:] if l}; good = [i for i, l in enumerate(L) if '\tsame\t' in l and l.count('?') >= 2 and not re.search('NativeView|_Retail|N_00|Constructor', l) and L[i].split('\t')[3] not in base]
    n = 0
    for i in random.sample(good, 12):                          # a: the landed name of a slot gets a wrong class; must appear as a rename line
        M = list(L); q = M[i].split('\t'); fn = q[3]; q0 = q[4]
        for j, l in enumerate(M):
            z = l.split('\t')
            if len(z) > 4 and z[3] == fn: z[4] = re.sub(r'@(\w+)@@', r'@Wrong\1@@', q0, count=1); M[j] = '\t'.join(z)
        fresh(); os.remove(F + '/research/C5/tmp/RENAMES.tsv'); put('SLOTTAB.tsv', '\n'.join(M)); run('renames.py'); n += any(l.startswith(fn) and 'Wrong' in l for l in out('RENAMES.tsv').split('\n'))
    ok['renames: wrong landed name'] = (n, 12); n = 0
    ren = [i for i, l in enumerate(L) if l.count('\t') > 5 and l.split('\t')[3] in base and l.split('\t')[5].startswith('?') and not l.split('\t')[5].startswith('??1') and '\trename\t' in base[l.split('\t')[3]]]
    for i in random.sample(ren, 12):                           # b: the PDB name of a renamed slot is another one; the proposal must follow, i.e. differ from the good run
        M = list(L); fn = M[i].split('\t')[3]
        for j, l in enumerate(M):
            z = l.split('\t')
            if len(z) > 5 and z[3] == fn: z[5] = '?Fault' + z[5][1:]; M[j] = '\t'.join(z)
        fresh(); os.remove(F + '/research/C5/tmp/RENAMES.tsv'); put('SLOTTAB.tsv', '\n'.join(M)); run('renames.py'); n += base[fn] not in out('RENAMES.tsv').split('\n')
    ok['renames: wrong PDB name'] = (n, 12)
def plan():
    em = lines('EMITTERS.tsv'); base = {tuple(l.split('\t')[:2]): l.split('\t')[2] for l in lines('ROWPLAN.tsv')[1:] if l}; h = em[0].split('\t'); c = [r for r in csv.DictReader(em, delimiter='\t') if base.get((r['table'], r['row'])) == 'script']; n = 0; m = 10; W = os.environ['FABLE_ROOT']
    fresh(); os.remove(F + '/research/C5/tmp/ROWPLAN.tsv'); pick = random.sample(c, m); T2 = []
    for r in pick:                                             # the row's class model loses every virtual: must become flat / needs_base, not `script`
        t = open(W + '/' + r['file'], errors='replace').read(); k = 'research/C5/tmp/fault_%s.cpp' % r['row']; open(F + '/' + k, 'w').write(re.sub(r'\bvirtual\b', '', t)); T2.append(dict(r, file=os.path.relpath(F + '/' + k, W)))
    put('EMITTERS.tsv', '\t'.join(h) + '\n' + ''.join('\t'.join(r[x] or '' for x in h) + '\n' for r in T2)); rc, o, e = run('plan_rows.py'); got = {tuple(l.split('\t')[:2]): l.split('\t')[2] for l in out('ROWPLAN.tsv').split('\n')[1:] if l} if os.path.exists(F + '/research/C5/tmp/ROWPLAN.tsv') else {}
    ok['plan_rows: model without virtuals'] = (sum(got.get((r['table'], r['row'])) != 'script' for r in pick), m); print('missed:', [(r['table'], r['row'], got.get((r['table'], r['row']))) for r in pick if got.get((r['table'], r['row'])) == 'script'])
def assemble():
    fresh(); rc, o, e = run('assemble.py', '--check'); print('good inputs:', rc, o.strip(), e[-300:]); n = 0; B = lines('batch.tsv'); RP = lines('ROWPLAN.tsv'); cl = open(R + '/EDITS.tsv').read()
    closing = [l.split('\t')[2] for l in cl.split('\n') if '\tauto_text\t' in l and l.split('\t')[-1].startswith('??_7') and l.split('\t')[4].startswith('rows/')]
    a = random.choice(closing); put('batch.tsv', '\n'.join('\t'.join(q[:3] + [q[3].replace(' right', ' WRONG')] + q[4:5] + ['no']) if (q := l.split('\t'))[0] == a else l for l in B)); rc, o, e = run('assemble.py', '--check'); ok['assemble: a proven row fails (%s)' % a] = (int(rc != 0 or o != 'checks hold'), 1); print(rc, o.strip(), e.strip().split('\n')[-1][:160])
    fresh(); t = next(l.split('\t')[0] for l in RP if '\t' in l and l.split('\t')[1] in closing); put('ROWPLAN.tsv', '\n'.join(l for l in RP if not l.startswith(t + '\t'))); rc, o, e = run('assemble.py', '--check'); ok['assemble: a table without rows (%s)' % t] = (int(rc != 0), 1); print(rc, e.strip().split('\n')[-1][:160])
    fresh(); p = open(R + '/tmp/CLAIMS_new.tsv').read(); put('CLAIMS_new.tsv', p.rstrip('\n') + '\n2026-12-24\tB\t%s\tnaming\tclaimed\tdeliberate mistake\n' % a); rc, o, e = run('assemble.py', '--check'); g = subprocess.run([sys.executable, '-c', 'import sys; sys.path.insert(0,%r); import claims; print(claims.holder(%r))' % (tools, a)], capture_output=True, text=True, env=dict(os.environ, S=F)).stdout.strip(); ok['assemble: a closing row is claimed by B'] = (int(g == 'B' and (rc != 0 or 'checks hold' in o and o != good)), 1); print(rc, g, o.strip(), e.strip().split('\n')[-1][:160])
    fresh(); d = F + '/research/C5/tmp/done'; os.remove(d); shutil.copytree(R + '/tmp/done', d); os.remove(d + '/%s.cpp' % a); rc, o, e = run('assemble.py', '--check'); ok['assemble: a row text is missing'] = (int(rc != 0), 1); print(rc, e.strip().split('\n')[-1][:160])
fresh(); good = run('assemble.py', '--check')[1]
for f in (renames, plan, assemble): f()
for k, v in ok.items(): print('%-60s noticed %d of %d' % (k, *v))
shutil.rmtree(F, ignore_errors=True)
