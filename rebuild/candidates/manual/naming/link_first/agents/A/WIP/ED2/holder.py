"""holder.py HEADDIR LIST ONLYFILE : rows whose own function does not name the copy. For each gone name: which other section of HEAD's object names it (the holder), the holder's landed address,
whether the own function names the holder and where retail goes there, and what Fable.exe holds at the holder's address at the same offset: must be the gone name's home."""
import sys,os
KEEP=os.environ['KEEP'];src=open(KEEP+'/prove.py').read();i=src.index('ok=0\nfor a,g');exec(src[:i].replace('hd,nd,lst=sys.argv[1:4]; only=set(open(sys.argv[4]).read().split()) if len(sys.argv)>4 else None','hd,lst,oo=sys.argv[1:4]; only=set(open(oo).read().split())').replace('sys.argv[3]','sys.argv[2]'))
at={}
for k,v in self_.items(): at.setdefault(N(v),set()).add(k)
def val(va,t): w=struct.unpack('<i',rd(va))[0]; return (va+4+w)&0xffffffff if t==0x14 else w&0xffffffff
if __name__=='__main__':
  for a,g in R.items():
    hs,hy=DC.read(hd+'/'+a+'.obj'); leaf=N(self_[a])
    own=[y for y in hy.values() if N(y['name'])==leaf and y['sec']>0][0]
    for k,hm in g.items():
        for si,s in enumerate(hs):
            for o,x,t in s['rel']:
                if N(hy[x]['name'])!=N(k) or s['name'].startswith('.debug'): continue
                hn=s['leader'] or '?'; ha=sorted(at.get(hn,())); res=[]
                for h in ha: res.append('%s+%x -> %08x %s'%(h,o,val(int(h,16)+o,t),'OK' if val(int(h,16)+o,t)==int(hm,16) else 'NOT '+hm))
                c=[(o2,val(int(a,16)+o2-own['value'],t2)) for o2,x2,t2 in hs[own['sec']-1]['rel'] if N(hy[x2]['name'])==hn]
                print(a,'home',hm,'| holder',hn[:75],'|',' ; '.join(res) or 'holder has no landed row','| own function names the holder %d times, retail goes to %s'%(len(c),sorted({'%08x'%z[1] for z in c})))
