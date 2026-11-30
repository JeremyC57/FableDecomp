#!/usr/bin/env python3
"""contract2.py <inc_tree> <probe_dir> <out.tsv> <outdir>: the branch contract of each failing gen_port layout probe (HP7's
work/lay/<addr>_probe.cpp: branch macros, prerequisite includes, the class header, sizeof). Per probe:
  1. the landed row sources / tests that include the class header AND define every probe macro above that include (the branch's
     includers); the contract candidates = the FABLE_* macros all of them define first (intersection; else those >= 90% define);
  2. clang compiles the probe with the candidates added (gen_port's probe flags); if it passes, a greedy minimisation drops each added
     macro that is not needed (one at a time, in reverse order), leaving a minimal added set;
  3. writes probe, class header, n branch includers, minimal added macros (or FAIL + first error), and <outdir>/<probe>.cpp (the
     minimal probe). Text and clang only (no VC7.1). Repo root, python3 -I -B, lane env (S)."""
import sys, os, re, subprocess, collections
inc, pd, outp, od = sys.argv[1:5]; os.makedirs(od, exist_ok=True); S = os.environ['S']
bc = open('rebuild/build_candidates.ps1', encoding='utf-8-sig', errors='replace').read(); files = []
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", bc, re.S):
    d = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
    if d.get('Source'): files.append('rebuild/src/compiled/' + d['Source'])
    if d.get('TestSource'): files.append('rebuild/tests/' + d['TestSource'])
TXT = {}
def text(f):
    if f not in TXT:
        try: TXT[f] = open(f, encoding='utf-8', errors='replace').read()
        except OSError: TXT[f] = ''
    return TXT[f]
CL = ['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
      '-w', '-Xclang', '-fno-wchar', '-I' + inc, '-isystem', S + '/wine/vc71/include', '-fsyntax-only']
def build(macros, incs, tail):
    return ''.join(f'#define {m}\n' for m in macros) + ''.join(f'#include "{h}"\n' for h in incs) + tail
def errs(src, tag):
    p = f'{od}/{tag}.cpp'; open(p, 'w').write(src)
    r = subprocess.run(CL + [p], capture_output=True, text=True, errors='replace')
    return [l for l in r.stderr.split('\n') if ' error: ' in l]
DEFS = None
def type_home(name):
    global DEFS
    if DEFS is None:
        DEFS = {}
        for dp, dn, fn in os.walk(inc):
            if '_quarantine' in dp or '/candidates' in dp: continue
            for f in fn:
                if not f.endswith('.h'): continue
                pth = os.path.join(dp, f); rel = os.path.relpath(pth, inc)
                for m in re.finditer(r'^\s*(?:class|struct|enum)\s+(?:FABLE_\w+\s+)?(\w+)\b[^;\n]*(?:\{|$)', open(pth, encoding='utf-8', errors='replace').read(), re.M):
                    DEFS.setdefault(m.group(1), []).append(rel)
    hs = DEFS.get(name, [])
    for pref in (f'engine/{name}.h', 'fable_string.h' if name in ('CCharString', 'CWideString') else ''):
        if pref in hs: return pref
    return hs[0] if len(hs) == 1 else None
o = open(outp, 'w'); o.write('probe\theader\tn_branch_includers\tresult\tadded\n')
ONLY = set(os.environ.get('C2_ONLY', '').split()) or None
for fn in sorted(os.listdir(pd)):
    if ONLY and fn[:-4] not in ONLY: continue
    if not fn.endswith('.cpp'): continue
    t = open(f'{pd}/{fn}').read(); tag = fn[:-4]
    pm = re.findall(r'^#define (\w+)', t, re.M); incs = re.findall(r'^#include "([^"]+)"', t, re.M)
    tail = ''.join(l + '\n' for l in t.split('\n') if l.startswith('int '))
    hdr = incs[-1]; pat = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"' + re.escape(hdr) + '"', re.M); sets = []; allsets = []
    for f in files:
        x = text(f); m = pat.search(x)
        if not m: continue
        dm = set(re.findall(r'^[ \t]*#[ \t]*define[ \t]+(FABLE_\w+)', x[:m.start()], re.M))
        if all(p in dm for p in pm): sets.append(dm)
        allsets.append(dm)
    if not sets and allsets: sets = allsets; tag_nb = True   # no includer defines every probe macro: use all of the header's includers
    if not sets: o.write(f'{tag}\t{hdr}\t0\tNO_INCLUDER\t-\n'); continue
    cand = set.intersection(*sets)
    c = collections.Counter(x for s in sets for x in s)
    tries = [sorted(cand - set(pm)), sorted(x for x, n in c.items() if n >= 0.9 * len(sets) and x not in pm)]
    done = False
    for k, add in enumerate(tries):
        if errs(build(pm + add, incs, tail), tag): continue
        need = list(add)
        for x in reversed(add):
            trial = [y for y in need if y != x]
            if not errs(build(pm + trial, incs, tail), tag): need = trial
        open(f'{od}/{tag}.cpp', 'w').write(build(pm + need, incs, tail))
        o.write(f"{tag}\t{hdr}\t{len(sets)}\tPASS{'_ALL' if k == 0 else '_90'}\t{'+'.join(need) or '-'}\n"); done = True; break
    if not done:
        # 4. prerequisite includes: an unknown / incomplete / undeclared type adds the shared header that defines it (gen_port's
        #    type_home rule, also for `incomplete` types), after the candidate macros; then the same minimisation of the macros
        add = tries[1]; pre = []
        for _ in range(8):
            e = errs(build(pm + add, pre + incs, tail), tag)
            if not e: break
            h = None
            for l in e:
                mu = re.search(r"unknown type name '(\w+)'|use of undeclared identifier '(\w+)'|no template named '(\w+)'|incomplete (?:result |return )?type '(?:const )?(?:class |struct )?(\w+)'|incomplete type '(?:const )?(?:class |struct )?(\w+)'|undefined template '(\w+)", l)
                if mu:
                    h = type_home(next(g for g in mu.groups() if g))
                    if h and h not in pre and h not in incs: break
                    h = None
            if not h: break
            pre.append(h)
        if not e:
            need = list(add)
            for x in reversed(add):
                trial = [y for y in need if y != x]
                if not errs(build(pm + trial, pre + incs, tail), tag): need = trial
            open(f'{od}/{tag}.cpp', 'w').write(build(pm + need, pre + incs, tail))
            o.write(f"{tag}\t{hdr}\t{len(sets)}\tPASS_INC\t{'+'.join(need) or '-'} | {'+'.join(pre)}\n"); o.flush(); continue
        e = errs(build(pm + tries[1], incs, tail), tag)
        o.write(f"{tag}\t{hdr}\t{len(sets)}\tFAIL\t{re.sub(r'^.*?/include/', '', e[0])[:200] if e else '?'}\n")
    o.flush()
print('done')
