"""libbytes.py CODAApi.lib FABLE_EXE: the two constructors in the library's CodaContext.obj against Fable.exe: length, bytes outside the relocation fields, and what each field refers to. Prints no bytes."""
import struct,sys
def objs(p):
    d=open(p,'rb').read(); o=8; ln=b''
    while o+60<=len(d):
        n=d[o:o+16].decode('latin1').rstrip(); z=int(d[o+48:o+58]); b=d[o+60:o+60+z]
        if n=='//': ln=b
        elif n!='/':
            if n[0]=='/': n=ln[int(n[1:]):].split(b'\0')[0].decode('latin1')
            yield n,b
        o+=60+z+(z&1)
E=open(sys.argv[2],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; base=struct.unpack_from('<I',E,pe+52)[0]
def off(va):
    for i in range(ns):
        vs,va0,rs,rp=struct.unpack_from('<IIII',E,so+40*i+8)
        if va0<=va-base<va0+rs: return rp+va-base-va0
want={'??0CCoda3DSource@@QAE@XZ':0xc3d970,'??0CCodaEnvironment@@QAE@XZ':0xc3cea0}
for n,b in objs(sys.argv[1]):
    if not n.lower().endswith('codacontext.obj'): continue
    m,k,_,ps,nsym,oh,_=struct.unpack_from('<HHIIIHH',b); st=ps+18*nsym
    def nm(i): e=ps+18*i; return b[e:e+8].rstrip(b'\0').decode('latin1') if b[e:e+4]!=b'\0'*4 else b[st+struct.unpack_from('<I',b,e+4)[0]:].split(b'\0')[0].decode('latin1')
    i=0
    while i<nsym:
        e=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,e+8); N=nm(i)
        if N in want and s>0:
            q=20+oh+40*(s-1); sz,rp,rl,_,nr=struct.unpack_from('<IIIIH',b,q+16); f=off(want[N]); mask=set(); R=[]
            for j in range(nr):
                ra,rs,rt=struct.unpack_from('<IIH',b,rl+10*j); mask|=set(range(ra,ra+4)); x=struct.unpack_from('<I',E,f+ra)[0]; R.append('+0x%X %s -> 0x%08X'%(ra,nm(rs),x if rt==6 else (want[N]+ra+4+x)&0xffffffff))
            bad=sum(b[rp+j]!=E[f+j] for j in range(sz) if j not in mask); nxt=E[f+sz]
            print('0x%08X %s: length %d, bytes that differ outside the fields %d, next byte in Fable.exe is padding: %s'%(want[N],N,sz,bad,nxt in(0xcc,0x90))); print('\n'.join('   '+x for x in R))
        i+=1+a
