"""diffcopy.py KDIR SYMBOL ADDR..: relocations of SYMBOL's section in KDIR/hh and KDIR/no, and which functions refer to it"""
import sys; sys.path.insert(0,'LANEROOT/p9_b7/krw/toolpatch/new/tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
from objeq_rename import coff
K,S,*A=sys.argv[1:]
for a in A:
    for d in ('hh','no'):
        s,y=coff('%s/%s/%s.obj'%(K,d,a)); f=[q for q in y.values() if q['name']==S and q['sec']>0]
        print(a,d,f and s[f[0]['sec']-1]['size'])
        own={}
        for q in y.values():
            if q['typ']==32 and q['sec']>0: own.setdefault(q['sec'],q['name'])
        for i,x in enumerate(s,1):
            for r in x.get('relocs',x.get('rel',[])):
                n=r[1] if isinstance(r[1],str) else y.get(r[1],{}).get('name','?')
                if f and i==f[0]['sec']: print('   in it',hex(r[0]),n)
                if n==S: print('   called by',own.get(i,x.get('name')))
