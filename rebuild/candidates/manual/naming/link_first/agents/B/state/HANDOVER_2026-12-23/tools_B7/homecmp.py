# homecmp.py HOMEOBJ HOMESYM OBJ SYM : a copy against the home's own symbol, names aside: bytes and relocation targets
import sys,re
exec(open('LANEROOT/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0])
H,_=rd(sys.argv[1]); N,_=rd(sys.argv[3]); h=H[sys.argv[2]]; n=N[sys.argv[4]]
print('size',len(h[1]),len(n[1]),'bytes','same' if h[1]==n[1] else 'DIFF at '+str([i for i,(x,y) in enumerate(zip(h[1],n[1])) if x!=y][:12]))
for x,y in zip(h[2],n[2]):
    if x!=y: print('  ',x[0],y[0],x[1][:100],'|',y[1][:100])
