"""o.py : 0051f070 0051fba0: the unused local operator== of CCharString and the made-up Compare_00411570 go -> w/o1"""
import os,re
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/o1/'"))
for a in '0051f070 0051fba0'.split():
    p,t=rd(a); i=t.index('int __fastcall Compare_00411570'); j=t.index('\n}\n',i)+3; t=t[:i]+t[j:]
    assert 'Compare_00411570' not in t; wr(p,t)
open(D+'rows','w').write('0051f070\n0051fba0\n')
