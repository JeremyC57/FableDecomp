"""unused.py HEADDIR NEWDIR HOLDERPART COPYPART ROW... : the four conditions of main's ruling of 2026-12-23 for a copy that only an unused holder copy names. Offsets in Fable.exe and in the copy are printed as they are."""
import sys,os
exec(open(os.environ['KEEP']+'/prove2.py').read().split("if __name__=='__main__':")[0])
hd,nd,HP,CP_=sys.argv[1:5];rows=sys.argv[5:];S_=selfs(rows);AT=collections.defaultdict(set)
for k,v in S_.items(): AT[N(v)].add(k)
BY={}
for a in rows:
    hs,hy=DC.read(hd+'/'+a+'.obj')
    cp={N(z['name']) for z in hy.values() if CP_ in z['name'] and z['sec']>0 and z['cls']==2}
    for c in sorted(cp):
        ch=AT.get(c,set())
        for i,sc in enumerate(hs):
            if sc['name'].startswith('.debug'): continue
            for o,x,t in sc['rel']:
                if N(hy[x]['name'])!=c: continue
                H=sc['leader']; hh=AT.get(H,set())
                used=[(s2['leader'] or s2['name'],'%x'%o2) for s2 in hs if not s2['name'].startswith('.debug') and s2 is not sc for o2,x2,t2 in s2['rel'] if N(hy[x2]['name'])==H]
                line='%s copy %s home %s | holder %s landed %s | 1 used by %s'%(a,c[:60],sorted(ch),(H or '?')[:60],sorted(hh),used or 'nothing')
                if len(hh)==1 and len(ch)==1:
                    hb=int(min(hh),16); v=val(hb+o,t); raw=rd(hb,0x80); at=[k for k in range(0x7c) if struct.unpack_from('<I',raw,k)[0]==int(min(ch),16)]
                    line+=' | 2 same offset +%x: %s; address found in the landed row at %s'%(o,'OK' if '%08x'%v==min(ch) else 'NO',['+%x'%k for k in at])
                print(line)
