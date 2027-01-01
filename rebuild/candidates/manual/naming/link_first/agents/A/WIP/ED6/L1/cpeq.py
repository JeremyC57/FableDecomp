"""cpeq.py SUBSTR ADDR OBJ.. : copies whose symbol holds SUBSTR against Fable.exe at ADDR"""
import os,sys,glob
SUB,AD=sys.argv[1],int(sys.argv[2],16); OB=sys.argv[3:]
src=open(os.environ['S']+'/keep/ED6/survey.py').read(); sys.argv=['x','/dev/null']; exec(src[:src.index('def one(p)')]); src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nmain()')])
for p in OB:
    for k,(s,b,R) in funcs(p).items():
        if SUB in k:
            x=bytearray(rd(AD,len(b))); q=bytearray(b)
            for o,_ in R:
                for z in range(4): x[o+z]=q[o+z]=0
            print(p[-22:],s,len(b),'EQUAL' if x==q else 'differs',k[:90])
