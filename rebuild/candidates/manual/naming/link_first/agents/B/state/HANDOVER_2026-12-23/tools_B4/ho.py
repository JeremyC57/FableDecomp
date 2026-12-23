"""ho.py ADDR.. : HEAD object of a landed home from x2 into k10/g/<a>_h (home objects for copies.py)"""
import sys,re; src=open('LANEROOT/p9_b4/x/grade_1.py').read(); src=src[:src.index('def one(a)')]; av=sys.argv[1:]; exec(src)
for a in av: h=g(a,'rebuild/src/compiled/'+C[a]['Source'],'h'); print(a,h[0],h[2],flush=True)
