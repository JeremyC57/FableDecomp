"""outside.py ADDR... : rows outside the kit: names in the old object ($L/fa/ADDR.o.obj) that the new one lacks and the other way round, anonymous namespaces aside; and the leaf's bytes"""
import os,re,sys
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
F=os.environ['L']+'/fa/'; N={}
for a in sys.argv[1:]:
    g={}
    for e in 'on':
        p=F+'%s.%s.obj'%(a,e)
        if not os.path.exists(p): print(a,'NO OBJECT',e); break
        s,y=coff(p); g[e]=({re.sub(r'\?A0x[0-9a-f]{8}','?A',x['name']) for x in y.values() if not re.match(r'\$[TL]\d',x['name'])},len(s))
    else:
        lost=tuple(sorted(g['o'][0]-g['n'][0])); won=tuple(sorted(g['n'][0]-g['o'][0]))
        if lost or won or g['o'][1]!=g['n'][1]: N.setdefault((lost,won),[]).append(a)
for (l,w),r in N.items(): print(len(r),' '.join(r)); print('   lost  ',*l,sep='\n      '); print('   gained',*w,sep='\n      ')
