"""eh.py OBJ : the unwind code. Every function of a .text$x section (and the handler) against Fable.exe: the address comes from the landed unwind row whose bytes and call targets fit; here: bytes at each landed address 0x012121E0..0x01212440, addresses left out, and the named target of every reloc resolved through the unit's own addresses"""
import sys,os; P=sys.argv[1]; sys.argv=['order.py']; sys.path.insert(0,os.environ['L']+'/kit_C_STRONG_2C/trial'); exec(open(os.environ['L']+'/kit_C_STRONG_2C/trial/order.py').read().split('for p in A:')[0])
Y,sec=parse(P); base={}                                    # section -> address of its first byte in Fable.exe, for the .text sections that are known
nm={}
for x,v,s,c,i in Y:
    if s>0 and sec[s][0].startswith('.text') and not x.startswith(('.','$L')) and '__ehhandler' not in x and not x.startswith('__unwind'):
        va=next((a for q,k,a in AD if k in x and q in x),0)
        if va: nm[x]=va
ext={'??1PKCProtectionInstance@@QAE@XZ':0xc0ffe0,'??1CString@@QAE@XZ':0xc0ba40,'??3@YAXPAX@Z':0xbfe9bc,'??1PKCCriticalSection@@QAE@XZ':0xc1c820,'??1PKCSemaphore@@QAE@XZ':0xc29fb0,'___CxxFrameHandler':0xbfeb34}
# each handler section: found through the function that pushes __ehhandler (push imm32 at +3)
h={}
for x,va in nm.items():
    for s in sec:
        pass
loc={x:(s,v) for x,v,s,c,i in Y if s>0}
ok=bad=0; cov=[]
for x,(s,v) in sorted(loc.items(),key=lambda q:q[1]):
    if not x.startswith('__ehhandler$'): continue
    f=x[len('__ehhandler$'):]
    if f not in nm: print('no address',f); continue
    b=sec[loc[f][0]][1][loc[f][1]:]; k=b.find(b'\x68'); ph=struct.unpack('<I',rd(nm[f]+k+1,4))[0]; start=ph-v; L=len(sec[s][1]); y=bytearray(rd(start,L)); z=bytearray(sec[s][1]); w=[]
    for o,t,n in sec[s][2]:
        if t==20:
            tg=(start+o+4+struct.unpack_from('<i',y,o)[0])&0xffffffff; e=nm.get(n) or ext.get(n); w.append((n,tg==e) if e else (n,'? %x'%tg))
        z[o:o+4]=y[o:o+4]=b'\0'*4
    d=sum(i!=j for i,j in zip(y,z)); g=all(r is True for n,r in w); ok+=not d and g; bad+=bool(d) or not g; cov.append((start,start+L))
    print('%08x-%08x %3d bytes, %d differ, %d call targets %s  %s'%(start,start+L,L,d,len(w),'right' if g else [q for q in w if q[1] is not True],f[:60]))
print('sections',ok,'equal',bad,'not'); cov.sort(); rows=[int(a,16) for a in C() if '012121e0'<=a<'01212440']; print('unwind rows',len(rows),'inside',sum(any(a<=r<b for a,b in cov) for r in rows),[hex(r) for r in rows if not any(a<=r<b for a,b in cov)])
