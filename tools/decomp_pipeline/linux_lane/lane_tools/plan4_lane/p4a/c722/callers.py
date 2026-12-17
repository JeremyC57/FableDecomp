import sys,re,bisect,struct,os
S='/tmp/claude-0/s/998039617953/scratchpad'; W=S+'/wt_p4a22'
src=open(S+'/p4a/c722/callmatch.py').read(); src=src[:src.index('L=[l.rstrip')]
src=src.replace("rec=json.load(open(S+'/p4a/c722/rec.json'))","rec={}")
exec(src)
import glob
for a in sys.argv[1:]:
    x=int(a,16); out=[]
    # also jmp/push refs: scan for absolute dwords and rel32 jumps
    for s in RET.callers(x):
        i=bisect.bisect_right(ret,s)-1; c=ret[i]; f=glob.glob(W+'/rebuild/src/compiled/00/%02x/*_%08x.cpp'%((c>>16)&0xff,c))
        out.append('%08x%s'%(c,'' if f else '(norow)'))
    # absolute refs (vftables, pointers)
    d=RET.d; b=struct.pack('<I',x); n=d.count(b)
    print(a,'callers:',' '.join(sorted(set(out))),'| absrefs:',n)
