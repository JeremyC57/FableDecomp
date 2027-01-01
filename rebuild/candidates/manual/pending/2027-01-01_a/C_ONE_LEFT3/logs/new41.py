"""new41.py : the 41 row texts that landed between the kit's base b806cadb10 and 2096d0f2d3, compiled at 2096d0f2d3 without (a) and with (b) the kit's four headers: same objects? does one define or name a spelling that the kit deletes or gives to a row?"""
import struct,os,re
S=os.environ['S']; N=S+'/lanes/ED2/n1/w/n41/'; KD=S+'/codex_review/kits/C_ONE_LEFT3/'
def syms(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; i=0; r=[]
    while i<ns:
        o=ps+18*i; x=b[o:o+8]; x=x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]; v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8); r.append((x.decode('latin1'),s)); i+=1+a
    nm={}; i=0
    while i<ns:
        nm[i]=re.sub(r'\?A0x[0-9a-f]{8}','?A',r[len(nm)][0]); i+=1+b[ps+18*i+17]
    Q=[]
    for k in range(n):
        q=20+oh+40*k; z,f,rr=struct.unpack_from('<III',b,q+16); nr=struct.unpack_from('<H',b,q+32)[0]; s=b[q:q+8].rstrip(b'\0')
        if s.startswith(b'.debug'): continue
        Q.append((s,b[q+36:q+40],b[f:f+z] if f else z,[(struct.unpack_from('<I',b,rr+10*j)[0],nm[struct.unpack_from('<I',b,rr+10*j+4)[0]],b[rr+10*j+8:rr+10*j+10]) for j in range(nr)]))
    return (Q,sorted((x[0] if 'A0x' not in x[0] else re.sub(r'\?A0x[0-9a-f]{8}','?A',x[0]),x[1]) for x in r)),r
T=[l.rstrip('\n').split('\t') for l in open(KD+'TABLE_CHANGES.tsv',encoding='latin1')][1:]; old={q[1] for q in T if q[0]=='delete'}; new={q[1] for q in T if q[0]=='add'}
new|={l.split('\t')[1] for l in open(KD+'SELF_SYMBOLS.tsv',encoding='latin1').read().splitlines() if '\t' in l}; old-=new
rows=open(N+'rows').read().split(); d=0; h=[]
for a in rows:
    x,s=syms(N+'a/on/obj/%s.obj'%a); y,_=syms(N+'b/on/obj/%s.obj'%a); d+=x!=y; h+=[(a,'deleted' if q in old else 'kit',q,'defines' if sec>0 else 'refers') for q,sec in s if q in old|new]
print('rows',len(rows),'objects that differ with the kit headers (sections, flags, bytes, relocations, symbols; the debug section with the file path and the hash of an unnamed namespace left out)',d,'| deleted spellings looked for',len(old),'names of the kit',len(new))
for q in h: print(*q)
print('hits',len(h))
c=[a for a in '00477428 0051c110 0051c800 00c3d090 004773f1'.split() if any(q in old|new for q,_ in syms(S+'/lanes/ED2/n1/w/LEFT3/on/obj/%s.obj'%a)[1])]; o=[a for a in '00477428 0051c110 006d6870 004773f1'.split() if any(q in old for q,_ in syms(S+'/lanes/ED2/n1/w/LEFT3/oh/obj/%s.obj'%a)[1])]
print('control: the reader finds the names in the kit\'s objects',*c,'and deleted ones in HEAD\'s objects',*o)
