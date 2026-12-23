"""gate6class.py: one word per patched row from gate6.pkl: OK / BETTER / RECORD (vtrecord.py's rule holds) / STOP + reason -> work/gate6_class.pkl (PROVEN.gate_step_6)."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base import *; import pickle, subprocess
R = pickle.load(open(ME + '/work/gate6.pkl', 'rb')); K = ME + '/work/vk'; os.makedirs(K + '/_work/obj', exist_ok=True); X = {}
for o, (t, rc, why) in R.items():
    if not rc: X[o] = 'OK' if t == 'OK' else 'BETTER'; continue
    for s, f in (('new', f'{ME}/work/cl_keep/{o}.obj'), ('head', f'{S}/lanes/LK2/lp4/obj/{o}.obj')):
        l = f'{K}/_work/obj/{o}.{s}.obj'; os.path.lexists(l) and os.remove(l); os.symlink(f, l)
    r = subprocess.run(['python3', ME + '/tools/vtrecord.py', K, f'{ME}/work/vt/h_{o}.txt', f'{ME}/work/vt/n_{o}.txt', o, 'check'], cwd=W, capture_output=True, text=True); l = (r.stdout.strip().split('\n') or ['?'])[-1]
    X[o] = 'RECORD ' + l.split('RECORD ')[1][:9] if not r.returncode else 'STOP ' + (why[0][5:] if why else '?')[:200] + ' | ' + l[9:]
pickle.dump(X, open(ME + '/work/gate6_class.pkl', 'wb')); g = {r['row']: re.sub(r'_\d+$', '', r['group']) for r in rd('PROVEN.tsv')}; c = collections.Counter((g[o], x.split(' ')[0] + (' ' + x.split(' ')[1] if x[0] == 'R' else '')) for o, x in X.items())
for k, v in sorted(c.items()): print(v, *k)
print(len(X)); w = collections.Counter(re.sub(r'\?\?_7\S+', 'T', x.split(' | ')[1])[:110] for x in X.values() if x[:4] == 'STOP'); [print(n, k) for k, n in w.most_common(14)]
