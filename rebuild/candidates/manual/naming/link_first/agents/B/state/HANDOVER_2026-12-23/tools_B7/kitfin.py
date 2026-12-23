#!/usr/bin/env python3
"""kitfin.py KITDIR_SRC(kNN) KITNAME : copy kNN/out (minus _work) to $FABLE_KITS_OUT/KITNAME; add logs (KIT.tsv, HAND.tsv, edits.patch);
apply kNN/fix.py if present (post-build edits); write README.md from kNN/README.md (template, __BASE__ replaced); EXPECTED_MOVES from
kNN/MOVES.tsv if present; LEFT.tsv emptied if kNN/LEFT_EMPTY exists. Checks: no file > 400 KB, no scratch paths."""
import os, sys, shutil, subprocess, runpy
src, name = sys.argv[1], sys.argv[2]; S = os.environ['S']; W = os.environ['W']
out = os.path.join(os.environ['FABLE_KITS_OUT'], name)
shutil.rmtree(out, ignore_errors=True)
shutil.copytree(os.path.join(src, 'out'), out, ignore=shutil.ignore_patterns('_work'))
os.makedirs(out + '/logs', exist_ok=True)
for f in ('KIT.tsv', 'HAND.tsv', 'DECL.tsv', 'EMU_VALID.txt'):
    if os.path.exists(os.path.join(src, f)): shutil.copy(os.path.join(src, f), out + '/logs/' + (name + '.tsv' if f == 'KIT.tsv' else f))
if os.path.exists(src + '/edits.patch'): shutil.copy(src + '/edits.patch', out + '/logs/edits.patch')
if os.path.exists(src + '/MOVES.tsv'): shutil.copy(src + '/MOVES.tsv', out + '/EXPECTED_MOVES.tsv')
if os.path.exists(src + '/LEFT_EMPTY'): open(out + '/LEFT.tsv', 'w').write('owner\ttarget\tX\tP\treason\n')
for f in ('DECISIONS.tsv', 'DESCRIPTIVE.tsv', 'NAME_FIXES.tsv', 'TABLE_CHANGES.tsv', 'NOHOME_BOOK.tsv', 'SELF_SYMBOLS.tsv', 'RENAMED.tsv', 'LABELS.tsv', 'HOME_CHANGE.tsv', 'DIFFCOPY_OK.txt', 'DIFFCOPY_REF.tsv'):
    if os.path.exists(os.path.join(src, f)): shutil.copy(os.path.join(src, f), out + '/' + f)
if os.path.exists(src + '/fix.py'): runpy.run_path(src + '/fix.py', init_globals={'OUT': out})
if os.path.exists(src + '/newhdr.txt'):   # new headers: the builder cannot stage them
    import hashlib
    t = open(out + '/FILES.tsv').read().rstrip('\n').split('\n')
    for h in open(src + '/newhdr.txt').read().split():
        b = open(src + '/' + os.path.basename(h), 'rb').read(); d = out + '/stage/' + h; os.makedirs(os.path.dirname(d), exist_ok=True); open(d, 'wb').write(b)
        t = [l for l in t if l.split('\t')[0] != h] + ['\t'.join([h, hashlib.sha1(b).hexdigest(), str(b.count(b'\n')), 'stage/' + h, 'add', ''])]
    open(out + '/FILES.tsv', 'w').write('\n'.join(t) + '\n')
base = subprocess.run(['git', '-C', W, 'rev-parse', '--short=10', 'HEAD'], capture_output=True, text=True).stdout.strip()
import re as _re   # the build's own base, not the clone's state now (another kit may build there)
if os.path.exists(src + '/full.out'):
    m = _re.search(r'(?m)^base ([0-9a-f]{10})', open(src + '/full.out').read()); base = m[1] if m else base
r = open(src + '/README.md').read().replace('__BASE__', base); open(out + '/README.md', 'w').write(r)
bad = []
for d, _, fs in os.walk(out):
    for f in fs:
        p = os.path.join(d, f)
        if os.path.getsize(p) > 400 * 1024: bad.append('BIG ' + p)
        try:
            t = open(p, errors='replace').read()
            if '$S/...' in t: bad.append('SCRATCH ' + p)
        except Exception: pass
print('kit', out, 'base', base); print('\n'.join(bad) if bad else 'checks OK')
