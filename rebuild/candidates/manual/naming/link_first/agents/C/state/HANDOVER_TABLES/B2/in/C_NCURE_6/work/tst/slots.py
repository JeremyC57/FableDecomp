"""slots.py ROW: offsets of calls through tables, by row"""
import sys;sys.argv=['x']+sys.argv[1:];r=sys.argv[1]
import tg
from ext import *
tg.tabs();e,d,un,own=info(r)
for s in d:print(s,sorted({(tg.TABS[c][s].split('@')[0]+('/'+tg.TABS[c][s].split('@')[1])) for c in tg.TABS if s<len(tg.TABS[c]) and '@' in tg.TABS[c][s]}))
