"""sdkobj.py SYMBOLFILE: for each symbol (one a line) the member of CODAApi.lib that defines it: symbol TAB obj TAB function size"""
import os,sys,struct
b=open(os.environ['S']+'/sdk/gamecoda/tree/CODA/lib/Win32/CODAApi.lib','rb').read(); want=set(open(sys.argv[1]).read().split()); p=8; ln=b''; R={}
while p+60<=len(b):
    nm=b[p:p+16].decode('latin1').strip(); sz=int(b[p+48:p+58]); d=b[p+60:p+60+sz]; p+=60+sz+(sz&1)
    if nm=='//': ln=d; continue
    if nm=='/' : continue
    if nm[0]=='/' : i=int(nm[1:]); e=min(x for x in (ln.find(b'\0',i),ln.find(b'\n',i)) if x>=0); nm=ln[i:e].decode('latin1')
    if len(d)<20: continue
    m,ns,ts,ps,n,oh,ch=struct.unpack_from('<HHIIIHH',d)
    if m!=0x14c: continue
    st=ps+18*n; i=0; S=[]
    while i<n:
        s=d[ps+18*i:ps+18*i+18]; v,sn,ty,cl,ax=struct.unpack_from('<IhHBB',s,8)
        q=s[:8].rstrip(b'\0').decode('latin1') if s[:4]!=b'\0\0\0\0' else d[st+struct.unpack_from('<I',s,4)[0]:].split(b'\0',1)[0].decode('latin1')
        if sn>0 and q in want: R.setdefault(q,(nm.replace('\\','/').split('/')[-1].rstrip('/'),struct.unpack_from('<I',d,20+40*(sn-1)+16)[0]-v))
        i+=1+ax
for q in sorted(want): print(q,*R.get(q,('-','-')),sep='\t')
