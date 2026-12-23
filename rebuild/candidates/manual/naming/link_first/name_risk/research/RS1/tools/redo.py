"""redo.py <address> ...: plan these rows again with plan.py as it is now and write them to out/; prove.py must follow."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import plan as PL, pickle
from base import *
B = pickle.load(open(ME + '/work/bads.pkl', 'rb')); P = pickle.load(open(ME + '/work/plan.pkl', 'rb'))
for o in sys.argv[1:]:
    r = PL.plan(o, B[o]); P[o] = (r.log, r.no); open(f'{ME}/out/{o}.cpp', 'w', encoding='utf-8', errors='surrogateescape', newline='').write(r.text())
pickle.dump(P, open(ME + '/work/plan.pkl', 'wb'))
