import sys
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
def defs(p):
    secs,syms=coff(p); d={}
    for s in syms.values():
        if s['sec']>0 and not s['name'].startswith('.') and not s['name'].startswith('$'):
            sec=secs[s['sec']-1]; d[s['name']]=(sec['raw'],[(o,syms[i]['name']) for o,i,t in sec['rel']])
    return d
a,b=defs(sys.argv[1]),defs(sys.argv[2])
for n in sorted(set(a)&set(b)):
    x,y=a[n],b[n]
    m=set()
    for o,_ in x[1]+y[1]: m.update(range(o,o+4))
    eq=len(x[0])==len(y[0]) and all(i in m or x[0][i]==y[0][i] for i in range(len(x[0]))) and [r[1] for r in x[1]]==[r[1] for r in y[1]]
    print('SAME' if eq else 'DIFF', len(x[0]), len(y[0]), n[:150])
