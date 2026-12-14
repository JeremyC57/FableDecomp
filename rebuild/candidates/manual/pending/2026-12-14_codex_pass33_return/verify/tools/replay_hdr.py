"""replay_hdr.py PATCHES.json BASE_INCLUDE OUT_INCLUDE: apply Codex's ordered header records with our own code; report misses, creates over
existing files, and lines removed (add-only check). The untrusted JSON is read as data only. (Pass 33 copy: an empty old_text on a missing file is a create.)"""
import json, sys, os, shutil, difflib, collections
P, BASE, OUT = sys.argv[1:4]
if os.path.exists(OUT): shutil.rmtree(OUT)
shutil.copytree(BASE, OUT, symlinks=False)
d = json.load(open(P)); prob = []; touched = collections.OrderedDict()
for i, r in enumerate(d):
    f = os.path.normpath(r['file'])
    assert not f.startswith('..') and not os.path.isabs(f), f
    p = os.path.join(OUT, f)
    act = r.get('action', 'edit')
    if act == 'edit' and r['old_text'] == '' and not os.path.exists(p): act = 'create'  # pass 33 form: a create is an edit of a missing file with empty old_text
    if act in ('create', 'add_file'):
        if os.path.exists(p): prob.append(f'{i}\tCREATE_OVER_EXISTING\t{f}')
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w', newline='').write(r['new_text']); touched.setdefault(f, 'new' if not os.path.exists(os.path.join(BASE, f)) else 'replaced')
        continue
    if not os.path.exists(p): prob.append(f'{i}\tEDIT_MISSING_FILE\t{f}'); continue
    t = open(p, newline='').read()
    n = t.count(r['old_text'])
    if n != 1: prob.append(f'{i}\tOLD_TEXT_COUNT_{n}\t{f}'); continue
    open(p, 'w', newline='').write(t.replace(r['old_text'], r['new_text'])); touched.setdefault(f, 'changed')
rem = []
for f, k in touched.items():
    b = os.path.join(BASE, f)
    if not os.path.exists(b): continue
    a = open(b, newline='').read().splitlines(); c = open(os.path.join(OUT, f), newline='').read().splitlines()
    for l in difflib.unified_diff(a, c, lineterm='', n=0):
        if l.startswith('-') and not l.startswith('---'): rem.append(f'{f}\t{l[1:][:200]}')
print('records', len(d), 'files', len(touched), collections.Counter(touched.values()), 'problems', len(prob), 'removed lines', len(rem))
for x in prob: print('PROB', x)
open(OUT + '.removed.tsv', 'w').write('\n'.join(rem) + '\n')
open(OUT + '.touched.tsv', 'w').write('\n'.join(f'{f}\t{k}' for f, k in touched.items()) + '\n')
