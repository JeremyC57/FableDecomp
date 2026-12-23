"""mistakes.py: puts one deliberate mistake into copies of proven rows and shows that prove.py + judge.py refuse every one, and that the same copies without a mistake pass."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from judge import *; import pickle, random, shutil
use, ns, inc, dep, grp, dropped, pol = pickle.load(open(ME + '/work/pack.pkl', 'rb')); P = pickle.load(open(ME + '/work/plan.pkl', 'rb')); random.seed(7); D = ME + '/work/mis'; shutil.rmtree(D, ignore_errors=True); os.makedirs(D)
rdo = lambda o: open(f'{ME}/out/{o}.cpp', encoding='utf-8', errors='surrogateescape', newline='').read()
def once(t, a, b): return t.replace(a, b, 1) if a in t else None
def last(t, a, b): i = t.rfind(a); return t[:i] + b + t[i + len(a):] if i >= 0 else None
def drop(o, t): x = next((x for x in P[o][0] if x[0] == 'A insert'), None); return last(t, x[2], '') if x else None
def sig(o, t): return last(t, 'virtual void Init();', 'virtual void Init(int);')
def cnst(o, t): return last(t, 'GetParentScript() const;', 'GetParentScript();')
def slot(o, t): return once(t, '#define FABLE_SLOT_FIRST 1\n', '#define FABLE_SLOT_FIRST 2\n')
def late(o, t): return re.sub(r'#define FABLE_SLOT_LAST (\d+)', lambda m: '#define FABLE_SLOT_LAST %d' % (int(m.group(1)) - 1), t, count=1) if 'FABLE_SLOT_LAST' in t else None
def swap(o, t):
    m = re.search(r'virtual void Main\(\) = 0;(\s*)virtual void Init\(\);', t); return t[:m.start()] + 'virtual void Init();' + m.group(1) + 'virtual void Main() = 0;' + t[m.end():] if m else None
def code(o, t): return last(t, 'Game->NewScriptFrame();', 'Game->NewScriptFrame(); Game->NewScriptFrame();')
def call(o, t): return re.sub(r'\bIsActiveThreadTerminating\b(?=\s*\()', 'IsActiveThreadTerminated', t) if len(re.findall(r'\bIsActiveThreadTerminating\s*\(', re.sub(r'//.*', '', t))) > 1 and 'bool IsActiveThreadTerminating() const;' in t else None
def novt(o, t): return once(t, '#include "engine/CPredicateBase.h"', '#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n#include "engine/CPredicateBase.h"') if 'NOVTABLE\n' not in t and grp[o] == 'PREDICATE' else None
if __name__ == '__main__':
    M = dict(override_dropped=drop, wrong_parameter=sig, const_dropped=cnst, first_slot_missing=slot, last_slot_missing=late, two_slots_exchanged=swap, own_code_changed=code, call_renamed=call, novtable_where_retail_stores_the_table=novt); made = {}
    for m, f in M.items():
        k = 0; l = list(use); random.shuffle(l)
        for o in l:
            t = f(o, rdo(o)) if o not in made else None
            if t is None or t == rdo(o): continue
            open(f'{D}/{o}.cpp', 'w', encoding='utf-8', errors='surrogateescape', newline='').write(t); made[o] = m; k += 1
            if k == 3: break
    pk = ME + '/work/mis.pkl'; os.path.exists(pk) and os.remove(pk); env = {**os.environ, 'SRC': D + '/%s.cpp', 'PKL': pk}
    subprocess.run(['nice', '-n', '10', 'python3', ME + '/tools/prove.py'] + sorted(made), env=env, stdout=subprocess.DEVNULL); V = pickle.load(open(pk, 'rb')); os.remove(pk)
    for o in made: open(f'{D}/{o}.cpp', 'w', encoding='utf-8', errors='surrogateescape', newline='').write(rdo(o))
    subprocess.run(['nice', '-n', '10', 'python3', ME + '/tools/prove.py'] + sorted(made), env=env, stdout=subprocess.DEVNULL); G = pickle.load(open(pk, 'rb'))
    # what account.py goes by: the row's verdict and, table by table, the state with the slots still wrong. A mistake is found when the row is refused, or when a table has more wrong slots than the
    # proven copy has (its lines then stay open); 'the same result' would be a miss
    n = 0; st = lambda v: {t[0]: set(t[3]) for t in v.get('tables', []) if len(t) > 3}
    for o, m in made.items():
        j = judge(o, V[o]); w = {t: sorted(x - st(G[o]).get(t, set())) for t, x in st(V[o]).items()} if not j else {}; w = {t: x for t, x in w.items() if x}; n += bool(j or w)
        print(m, o, 'REFUSED ' + j[:120] if j else 'LINES STAY OPEN ' + str(w)[:120] if w else 'MISSED', '| without the mistake:', judge(o, G[o]) or 'passes')
    print(n, 'of', len(made), 'mistakes found;', sum(not judge(o, G[o]) for o in made), 'of', len(made), 'pass without')
