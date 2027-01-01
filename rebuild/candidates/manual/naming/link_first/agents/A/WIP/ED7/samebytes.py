"""samebytes.py OBJDIR HOME... : RS4's copies with the proof 'same bytes, the differing names mean one address', checked again: the copy's bytes equal Fable.exe's at the home outside the address fields, and every
address field, resolved by self_symbols / reloc_bindings (or, for text and constants inside the object, by comparing the bytes), goes to the address that Fable.exe holds there. Writes nothing; one line per copy."""
import os,sys,struct
W=os.environ['W']; os.chdir(W); sys.path[:0]=[os.environ['KEEP'],W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit']; import homes as H, harmless_copy as HC
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]; im=bytearray(struct.unpack_from('<I',d,pe+24+56)[0]+0x1000)
for i in range(ns): vs,va,rs,rp=struct.unpack_from('<IIII',d,so+40*i+8); b=d[rp:rp+min(rs,vs or rs)]; im[va:va+len(b)]=b
AT={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); AT.setdefault(q[1],set()).add(int(q[0],16)) if len(q)>1 and len(q[0])==8 and q[0]!='address' else 0
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and len(q[1])==8:
        try: AT.setdefault(q[0],set()).add(int(q[1],16))
        except ValueError: pass
import glob,re
FI={}
for _p in glob.glob('rebuild/src/compiled/*/*/*.cpp'): FI.setdefault(_p[-12:-4],[]).append(_p)      # one listing of the tree, not one per address
def leaf(a):
    f=FI.get('%08x'%a,[]); m=f and re.search(r'^// Leaf: (\?\S+)',open(f[0],errors='replace').read(),re.M); return m and m[1]
bad=0;n=0
def check(p,h,f):
    o=HC.Obj(p); D=o.d; e=[(v,sc) for nm,v,sc,ty,cl in o.sym.values() if nm==f and sc>0]
    if len(e)!=1: return 'no definition'
    v,sc=e[0]; s=o.sec[sc-1]; c=bytearray(D[s[4]:s[4]+s[3]])[v:]
    while c and c[-1] in (0xcc,0x90): c.pop()
    r=bytearray(im[h-0x400000:h-0x400000+len(c)]); m=[]
    for k in range(s[7]):
        a,si,t=struct.unpack_from('<IIH',D,s[5]+10*k); a-=v
        if not 0<=a<len(c): continue
        ad=struct.unpack_from('<i',c,a)[0]; x=struct.unpack_from('<I',r,a)[0]; to=(x+h+a+4)&0xffffffff if t==20 else x; nm,sv,ss,_,cl=o.sym[si]; c[a:a+4]=r[a:a+4]=b'0000'; want=(to-ad)&0xffffffff
        if want in AT.get(nm,()) or leaf(want)==nm: continue
        if ss>0 and not o.sec[ss-1][9]&0x20:
            z=o.sec[ss-1]; q=D[z[4]+sv:z[4]+z[3]] if z[4] else b''
            if q and q==bytes(im[want-0x400000:want-0x400000+len(q)]): continue
        m.append('+%x %s, retail %08x'%(a,nm[:70],to))
    if c!=r: m.append('bytes differ')
    return ' ; '.join(m) or 'SAME'
if __name__=='__main__':
    for h in sys.argv[2:]:
        if ':' in h:      # HOME:ROW:SYMBOL, a pair that RS4 does not list
            h,a,f=h.split(':',2); w=check('%s/%s.obj'%(sys.argv[1],a),int(h,16),f); n+=1; bad+=w!='SAME'; print(h,a,w[:300]); continue
        for r in H.cc.get(h,[]):
            if not r['proof'].startswith('same bytes'): continue
            w=check('%s/%s.obj'%(sys.argv[1],r['row_with_the_copy']),int(h,16),r['function']); n+=1; bad+=w!='SAME'; print(h,r['row_with_the_copy'],w[:300])
    print(n,'copies, not the same:',bad)
