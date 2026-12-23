"""variants.py: a row whose edit does not prove is planned again with the other spellings of the same declaration (the base predicate with its table store;
a destructor left implicit as retail inlined it) and proven again; the first variant that proves replaces out/<addr>.cpp."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from judge import *; import pickle, subprocess, time
import plan as PL
if __name__ == '__main__':
    B = pickle.load(open(ME + '/work/bads.pkl', 'rb')); R = pickle.load(open(ME + '/work/prove.pkl', 'rb')); P = pickle.load(open(ME + '/work/plan.pkl', 'rb'))
    todo = [o for o, v in R.items() if judge(o, v)]; print(len(todo), 'not proven'); vf = ME + '/work/variant.pkl'; W_ = pickle.load(open(vf, 'rb')) if os.path.exists(vf) else {}
    for name, opt in (('novt0', {'novt0'}), ('nodt', {'nodt'}), ('nobase', {'nobase'}), ('novt0+nodt', {'novt0', 'nodt'}), ('noF', {'noF'}), ('noD', {'noD'}), ('noD+noF', {'noD', 'noF'})):
        d = f'{ME}/work/var_{name}'; os.makedirs(d, exist_ok=True); [os.remove(f'{d}/{f}') for f in os.listdir(d)]; L_ = {}
        for o in todo:
            PL.OPT.clear(); PL.OPT.update(opt)
            try: r = PL.plan(o, B[o])
            except AssertionError: continue
            t = r.text() if r.E else None
            if not t or t == open(f'{ME}/out/{o}.cpp', encoding='utf-8', errors='surrogateescape', newline='').read(): continue
            open(f'{d}/{o}.cpp', 'w', encoding='utf-8', errors='surrogateescape', newline='').write(t); L_[o] = (r.log, r.no)
        if not L_: continue
        pk = f'{ME}/work/prove_{name}.pkl'; os.path.exists(pk) and os.remove(pk)
        subprocess.run(['nice', '-n', '10', 'python3', ME + '/tools/prove.py'], env={**os.environ, 'SRC': d + '/%s.cpp', 'PKL': pk, 'LIMIT': '1500'}, stdout=subprocess.DEVNULL)
        V = pickle.load(open(pk, 'rb')); n = 0
        for o, v in V.items():
            if o in todo and not judge(o, v): todo.remove(o); R[o] = v; P[o] = L_[o]; W_[o] = name; n += 1; os.replace(f'{d}/{o}.cpp', f'{ME}/out/{o}.cpp')
        print(name, 'tried', len(L_), 'proven', n)
    for x, p in ((R, 'prove.pkl'), (P, 'plan.pkl'), (W_, 'variant.pkl')): pickle.dump(x, open(ME + '/work/' + p, 'wb'))
    print(len(todo), 'left')
