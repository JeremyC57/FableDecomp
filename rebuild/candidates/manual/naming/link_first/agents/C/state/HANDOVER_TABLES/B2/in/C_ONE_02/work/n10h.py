"""n10.py : cures after the 6b trial of 30 Dec (20 pairs): no new pick-any copy of a strong home, template instances as template definitions, one file for functions of one .cpp"""
import re,os,shutil
from base import *
st='w/C_ONE_02/rebuild/'
def p(a): return st+'src/compiled/'+ent[a]['Source']
def rd(q): return open(q,encoding='latin1',newline='').read().replace('\r\n','\n')
def wr(q,t): os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
def ed(a,*s):
    t=rd(p(a))
    for o,n in s: assert t.count(o)==1,(a,o[:80],t.count(o)); t=t.replace(o,n)
    wr(p(a),t)
