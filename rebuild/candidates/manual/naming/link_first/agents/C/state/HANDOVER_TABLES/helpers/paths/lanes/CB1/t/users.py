import sys,os
sys.argv,a=[sys.argv[0]],sys.argv[1:]
src=open(os.environ['L']+'/t/unitsame.py').read().split("o=os.environ")[0]; exec(src)
D=secs(a[0])
for k,(v,b,R) in D.items():
    for o,n in R:
        if any(x in n.decode() for x in a[1:]): print(k[:70],hex(o-0),n.decode()[:60])
