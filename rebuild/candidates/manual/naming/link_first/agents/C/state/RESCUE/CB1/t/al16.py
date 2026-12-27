"""al16.py KIT OBJDIR: alignment of each row's own function, HEAD object against new object; prints rows at a multiple of 16 in Fable.exe, or whose alignment changes, or that have 16 at another address. env KITS"""
import sys,struct,os,csv
K,O=sys.argv[1:3]; R=[l.split()[0][:8] for l in open(os.environ['KITS']+'/%s/rows.txt'%K)]
self={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); self[q[0]]=q[1]
new=dict(self)
for l in open(os.environ['KITS']+'/%s/SELF_SYMBOLS.tsv'%K):
    q=l.rstrip('\n').split('\t'); new[q[0]]=q[1]
def al(p,s):
    if not os.path.exists(p): return None
    d=open(p,'rb').read(); m,n,ts,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*ns; i=0
    while i<ns:
        b,v,sc,ty,cl,na=struct.unpack_from('<8sIhHBB',d,ps+18*i); nm=b.rstrip(b'\0').decode('latin1') if b[:4]!=b'\0'*4 else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0')[0].decode('latin1')
        if sc>0 and nm==s: s_=struct.unpack_from('<8sIIIIIIHHI',d,20+40*(sc-1)); return 1<<(((s_[9]>>20)&15)-1)
        i+=1+na
for a in R:
    h=al(O+'/%s.head.obj'%a,self.get(a)); n=al(O+'/%s.new.obj'%a,new.get(a)); m=int(a,16)%16
    if h!=n or m==0 or 16 in (h,n): print(a,'mod16',m,'HEAD',h,'kit',n,new.get(a))
