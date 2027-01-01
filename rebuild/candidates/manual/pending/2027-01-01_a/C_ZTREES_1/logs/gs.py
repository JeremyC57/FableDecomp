"""gs.py WITH WITHOUT OUT : per function of the unit: length of the object compiled with and without /GS, equal or not; references of Fable.exe's function to the security cookie 0x0139C8A8 and calls of __security_check_cookie 0x00BFE9F9"""
import sys,os,struct; K=os.path.dirname(os.path.abspath(__file__)); A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
E=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',E,60)[0]; o=struct.unpack_from('<H',E,e+20)[0]
def rd(va,n):
    for k in range(struct.unpack_from('<H',E,e+6)[0]):
        vs,a,rs,ro=struct.unpack_from('<IIII',E,e+24+o+40*k+8)
        if a<=va-0x400000<a+rs: p=ro+va-0x400000-a; return E[p:p+n]
def secs(p):
    b=open(p,'rb').read(); ns,_,sp,nsy=struct.unpack_from('<HIII',b,2); st=sp+18*nsy; R={}; i=0; S={}
    nm=lambda r: b[r:r+8].rstrip(b'\0').decode() if b[r:r+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,r+4)[0]:].split(b'\0',1)[0].decode()
    while i<nsy: r=sp+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,r+8); S[i]=(nm(r),v,s,c,t); i+=1+a
    for n,v,s,c,t in S.values():
        if t==0x20 and s>0: h=20+40*(s-1); sz,rp,rr=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]; R[n]=(b[rp:rp+sz],[(struct.unpack_from('<I',b,rr+10*k)[0],re.sub(r'^\$L\d+','$L',S[struct.unpack_from('<I',b,rr+10*k+4)[0]][0])) for k in range(nr)])
    return R
x,y=secs(A[0]),secs(A[1]); O=[]
for a in open(K+'/'+(A[3] if len(A)>3 else 'rows')).read().split():
    src=open(W+'rebuild/src/compiled/'+C()[a]['Source'],encoding='utf-8',errors='replace').read(); l=re.search(r'^// Leaf: (\S+)',src,re.M).group(1); n=len(x[l][0]); f=rd(int(a,16),n); ck=[i for i in range(n-3) if f[i:i+4]==b'\xa8\xc8\x39\x01']; ca=[i for i in range(n-4) if f[i]in(0xe8,0xe9) and (struct.unpack_from('<I',f,i+1)[0]+int(a,16)+i+5)&0xffffffff==0xbfe9f9]
    O.append('%s\t%s\t%d\t%d\t%s\t%d\t%d'%(a,l,n,len(y[l][0]),'same' if x[l]==y[l] else 'DIFFERENT',len(ck),len(ca)))
open(A[2],'w').write('row\tfunction\tbytes with /GS\tbytes without\tthe two\tFable.exe reads the cookie\tFable.exe calls the check\n'+'\n'.join(O)+'\n'); print('\n'.join(O))
