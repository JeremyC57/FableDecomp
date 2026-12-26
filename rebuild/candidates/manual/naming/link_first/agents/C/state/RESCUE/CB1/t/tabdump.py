"""tabdump.py OLD.obj NEW.obj...: every ??_7 table of the objects with its slots' symbols"""
import struct,sys
def tabs(p):
    b=open(p,'rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=b[sp+18*ns:]
    def nm(x): return st[struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0].decode() if x[:4]==b'\0\0\0\0' else x[:8].rstrip(b'\0').decode()
    Y={}; i=0
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; Y[i]=(nm(x),struct.unpack_from('<I',x,8)[0],struct.unpack_from('<h',x,12)[0]); i+=1+x[17]
    R={}
    for i,(s,v,c) in Y.items():
        if s.startswith('??_7') and c>0:
            h=b[20+oh+40*(c-1):]; sz,ro,rr=struct.unpack_from('<II',h,16)+(struct.unpack_from('<I',h,24)[0],); k=struct.unpack_from('<H',h,32)[0]
            q={struct.unpack_from('<I',b,rr+10*j)[0]:Y[struct.unpack_from('<I',b,rr+10*j+4)[0]][0] for j in range(k)}
            R[s]=[q.get(o,'-') for o in range(v,sz,4)]
    return R
if __name__=='__main__':
    for p in sys.argv[1:]:
        print('==',p.split('/')[-2:]); 
        for s,v in tabs(p).items(): print(s,len(v)); [print('   ',i,x[:110]) for i,x in enumerate(v)]
