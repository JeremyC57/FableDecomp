"""cmp3.py : the 30 rows of operator== and Compare: every function of the new object against HEAD's object, selection, bytes and call targets; only the functions that differ are printed (the hash of an unnamed namespace is left out of the comparison)"""
import os,sys,struct,glob
S=os.environ['S']; C='?Compare@?$CBasicString@D@@KIJPBD0@Z'
def funcs(p):
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; N={}; sel={}; D={}; i=0; ref=set()
    while i<nn:
        o=ps+18*i; x=b[o:o+8]; N[i]=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,s,ty,c,ax=struct.unpack_from('<IhHBB',b,o+8)
        if c==3 and ax and s>0 and v==0 and s not in sel: sel[s]=b[o+18+14]
        elif c==2 and s>0 and b[20+40*(s-1):].startswith(b'.text'): D[N[i]]=s
        i+=1+ax
    out={}
    for n,s in D.items():
        q=20+40*(s-1); z,r,rr=struct.unpack_from('<III',b,q+16); nr=struct.unpack_from('<H',b,q+32)[0]; R=[(struct.unpack_from('<I',b,rr+10*k)[0],N[struct.unpack_from('<I',b,rr+10*k+4)[0]]) for k in range(nr)]; out[n]=(sel.get(s),b[r:r+z],R)
    return out
import re
T=('??8?$CBasicString@D@@QBE_NABV0@@Z',C,'??8CCharString@@QBE_NABV0@@Z')
def main():
    G=lambda v: v and (v[0],v[1],[(o,re.sub(r'\?A0x[0-9a-f]{8}','?A0x',r)) for o,r in v[2]]); other=0
    for a in sys.argv[1:]:
        p='w/12D/' if os.path.exists('w/12D/on/obj/%s.obj'%a) else 'w/12cmp/'; h,n=funcs(p+'oh/obj/%s.obj'%a),funcs(p+'on/obj/%s.obj'%a); d=[k for k in sorted(set(h)|set(n)) if G(h.get(k))!=G(n.get(k))]; other+=any(k not in T for k in d)
        print(a,len(n),'functions; changed:',' | '.join('%s %s -> %s%s'%(k,h.get(k) and (h[k][0],len(h[k][1])),n.get(k) and (n[k][0],len(n[k][1])),' same bytes' if h.get(k) and n.get(k) and h[k][1]==n[k][1] else '') for k in d))
    print('rows with a change in any other function:',other)
main()
