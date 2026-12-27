"""stretch.py ADDR..: the run of functions around an address in Fable.exe without a padding byte (int3/nop) in front of any start"""
import os,sys,struct,bisect
S=os.environ['S']; sys.path.insert(0,S+'/wt_coord/tools/decomp_pipeline/crawl'); import rtti; F=sorted(rtti._starts())
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
for i in range(n):
    if d[o+40*i:o+40*i+5]==b'.text': vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*i+8)
by=lambda a: d[rp+a-va-0x400000]; pad=lambda a: by(a-1) in (0xcc,0x90)
for x in sys.argv[1:]:
    a=int(x,16); i=bisect.bisect_left(F,a); lo=hi=i
    if pad(F[i]): print(x,'padding right before it'); continue
    while lo>0 and not pad(F[lo]): lo-=1
    hi=i+1
    while hi<len(F) and not pad(F[hi]): hi+=1
    R=F[lo+1:hi]; print('%s in %08x..%08x: %d functions without padding, %d on a multiple of 16 (chance %.0f)'%(x,F[lo],F[hi],len(R),sum(q%16==0 for q in R),len(R)/16))
