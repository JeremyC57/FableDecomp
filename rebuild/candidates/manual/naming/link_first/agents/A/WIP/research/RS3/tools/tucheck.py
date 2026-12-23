import sys,pickle; from names import *; import objtab
exp=pickle.load(open(ME+'work/'+sys.argv[1]+'.exp','rb')); o=ME+'work/'+sys.argv[1]+'.obj'
objtab.objpath=lambda a:o; got=objtab.read('x'); ok=bad=0
for c,e in exp.items():
    g=got.get('??_7'+scope(c)+'@@6B@')
    if g==e: ok+=1
    else:
        bad+=1
        if bad<12: print(c,'no table' if g is None else (len(g),len(e),[(i,a,b) for i,(a,b) in enumerate(zip(g,e)) if a!=b][:3]))
print(sys.argv[1],'tables equal to the expected names',ok,'not',bad)
