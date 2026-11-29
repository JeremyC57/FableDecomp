#!/usr/bin/env python3
"""linkgate488.py (NF488: linkgate438 + the self flips of selfren.tsv in the watch set: the old self must not be DEFINED by
the new set and the new self must be DEFINED; renames.tsv may be empty).
linkgate438.py <batch> <tag> <definer addr...>: /FORCE link (link377.py) of the batch's HEAD objects + definer objects (work/g/<a>_D)
v the new objects + the same definers. Watch = every old and new symbol of renames.tsv. Pass: duplicates new <= HEAD, NEW_UNRESOLVED 0,
every new name DEFINED, every old stand-in name gone from the new set. Writes batches/<b>/evidence/linkgate.txt."""
import sys, os, glob, re, subprocess, csv, shutil
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
b, tag = sys.argv[1:3]; defs = sys.argv[3:]; B = W + '/batches/' + b
rows = open(B + '/rows.txt').read().split()
ren = [r for r in csv.reader(open(B + '/renames.tsv'), delimiter='\t') if r]
old = {r[1] for r in ren}; new = {r[2] for r in ren}
sren = [r for r in csv.reader(open(B + '/selfren.tsv'), delimiter='\t') if r] if os.path.exists(B + '/selfren.tsv') else []
sold = {r[1] for r in sren}; snew = {r[2] for r in sren}
watch = '^(' + '|'.join(re.escape(s) for s in sorted(old | new | sold | snew)) + ')$'
D = [W + '/work/g/%s_D/%s.obj' % (a, a) for a in defs if os.path.exists(W + '/work/g/%s_D/%s.obj' % (a, a))]
H = [glob.glob('%s/work/wd_%sh/*/*/%s/%s.obj' % (W, tag, a, a))[0] for a in rows]
N = [glob.glob('%s/work/wd_%sn/*/*/%s/%s.obj' % (W, tag, a, a))[0] for a in rows]
subprocess.run([sys.executable, W + '/tools/link377.py', b, watch] + D + H + ['--'] + D + N, capture_output=True, text=True)
lk = open(W + '/evidence/link_%s.txt' % b).read(); shutil.copy(W + '/evidence/link_%s.txt' % b, B + '/evidence/link.txt')
d = re.findall(r'^duplicates (\d+)', lk, re.M); parts = lk.split('## new set')
nu = re.findall(r'^NEW_UNRESOLVED (\S+)', lk, re.M)
newpart = parts[1].split('## diff')[0]
defined = set(re.findall(r'^DEFINED (\S+) in', newpart, re.M)); unres_new = set(re.findall(r'^UNRESOLVED \d+ (\S+)', newpart, re.M))
headunres = set(re.findall(r'^UNRESOLVED \d+ (\S+)', parts[0], re.M))
import collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
still = old & (unres_new | defined); why_still = {}
for s in still:
    users = [os.path.basename(o) for o in N if 'UND ' + s in nf.ext_syms(o)]
    renamers = {r[0] for r in ren if r[1] == s}
    why_still[s] = [u for u in users if u[:8] not in renamers]
# an old name may stay only where another batch row (that does not rename it) still binds it; objgate proves each renaming row's UND delta
ok = d and int(d[1]) <= int(d[0]) and not nu and new <= defined and not (old & defined) and all(why_still[s] for s in still) and snew <= defined and not (sold & defined)
s = ('%s: %d rows + %d definers; duplicates HEAD %s -> new %s; NEW_UNRESOLVED %d; new names defined %d/%d; HEAD unresolved stand-ins %d -> new %d; %s'
     % (b, len(rows), len(D), d[0], d[1], len(nu), len(new & defined), len(new), len(old & headunres), len(old & unres_new), 'PASS' if ok else 'FAIL')) + '; self flips: new self defined %d/%d, old self defined %d' % (len(snew & defined), len(snew), len(sold & defined)) + ''.join('; old %s still bound by %s' % (s[:60], ','.join(v)) for s, v in why_still.items())
open(B + '/evidence/linkgate.txt', 'w').write(s + '\n'); print(s)
