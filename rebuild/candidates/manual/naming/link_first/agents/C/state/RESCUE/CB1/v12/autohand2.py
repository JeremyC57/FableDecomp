"""autohand.py OLDDIR NEWDIR ROW...: HAND lines from the old and the new object of each row (targets read in Fable.exe); prints owner old new target"""
import os,re,sys,struct,glob
sys.path.insert(0,os.environ['L']+'/t'); import cmpx
E=open(os.environ['FABLE_EXE'],'rb').read(); L=os.environ['L']; OT=os.environ['OLDTREE']; NT=os.environ['W']
SS={l.split('\t')[0]:l.split('\t')[1].strip() for l in open(NT+'/rebuild/oracles/self_symbols.tsv') if '\t' in l}
def leaf(r,a): return (re.search(r'^// Leaf: (\S+)',open(glob.glob(r+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='utf-8',errors='replace').read(),re.M) or [0,'?'])[1]
for a in sys.argv[3:]:
    ln=leaf(NT,a); oo=sys.argv[1]+'/%s.obj'%a; on=sys.argv[2]+'/%s.obj'%a; d=open(oo,'rb').read(); c=[SS.get(a),leaf(OT,a)]; lo=None
    for x in c:
        if not x: continue
        if cmpx.sec(oo,x): lo=x; break
        for m in re.findall(rb'[?_@][!-~]*'+re.escape(x.encode())+rb'[!-~]*',d):
            if cmpx.sec(oo,m.decode()): lo=m.decode(); break
        if lo: break
    if not lo:   # the old source gave the row another symbol: the function of the same member name
        q=(re.match(r'\?\w+@',ln) or [0])[0]
        z=sorted({m.decode() for m in re.findall(re.escape(q.encode())+rb'[!-~]*',d)}) if q else []
        z=[x for x in z if cmpx.sec(oo,x)]
        if len(z)==1: lo=z[0]
    if not lo or not cmpx.sec(on,ln): print('# NOSEC',a,c,ln); continue
    print('\t'.join((a,lo,ln,a))); bo,ro=cmpx.sec(oo,lo); bn,rn=cmpx.sec(on,ln); ro=dict(ro); rn=dict(rn); base=int(a,16); seen=set()
    if set(ro)!=set(rn): print('# RELOCS',a,sorted(set(ro)^set(rn))); continue
    for k in sorted(ro):
        if ro[k]!=rn[k] and not ro[k].startswith(('__ehh','$')):
            v=struct.unpack_from('<I',E,base+k-0x400000)[0]; add=struct.unpack_from('<I',bn,k)[0]; t=v-add if 0x401000<=v<0x1500000 else (v+base+k+4)&0xffffffff
            l='\t'.join((a,ro[k],rn[k],'%08x'%t))
            if l not in seen: seen.add(l); print(l)
