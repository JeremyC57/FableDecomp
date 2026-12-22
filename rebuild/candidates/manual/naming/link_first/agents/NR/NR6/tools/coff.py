# coff.py [REGEX]: index of the GameCODA SDK libs: symbol -> (member, section bytes, relocs); prints vtable slots / function relocs for matching symbols
import sys,re,struct,pickle,os
LIB='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/sdk/gamecoda/tree/CODA/lib/Win32/'
P='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/nr/NR6/coff.pkl'
def members(b):
    p=8;ln=b''
    while p+60<=len(b):
        n=b[p:p+16].rstrip().decode('latin1');s=int(b[p+48:p+58]);d=b[p+60:p+60+s];p+=60+s+(s&1)
        if n=='//':ln=d;continue
        if n=='/' :continue
        if n[0]=='/' and n[1:].isdigit():
            o=int(n[1:]);n=ln[o:ln.find(b'\0',o)].decode('latin1')
        yield n,d
def coff(d):
    if struct.unpack_from('<H',d)[0]!=0x14c:return
    m,ns,t,ps,nsym,opt,ch=struct.unpack_from('<HHIIIHH',d);st=ps+18*nsym
    def nm(r):
        if r[:4]==b'\0\0\0\0':
            o=st+struct.unpack('<I',r[4:8])[0];return d[o:d.find(b'\0',o)].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    syms={};i=0;L=[]
    while i<nsym:
        r=d[ps+18*i:ps+18*i+18];v,sec,ty,cl,na=struct.unpack('<IhHBB',r[8:18]);syms[i]=nm(r[:8]);L.append((syms[i],v,sec,cl));i+=1+na
    S=[]
    for k in range(ns):
        h=20+opt+40*k;nme,vs,va,sz,pr,prl,pl,nr,nl,fl=struct.unpack_from('<8sIIIIIIHHI',d,h)
        rel=[]
        for j in range(nr):
            a,si,ty=struct.unpack_from('<IIH',d,prl+10*j);rel.append((a,syms.get(si),ty))
        S.append((nme.rstrip(b'\0').decode('latin1'),d[pr:pr+sz],rel,fl))
    for n,v,sec,cl in L:
        if sec>0 and cl in(2,3) and not n.startswith('.'):
            s=S[sec-1];yield n,(v,s[0],s[1],s[2])
def build():
    I={}
    for l in ('CODAApi.lib','CODAApiDbg.lib'):
        for n,d in members(open(LIB+l,'rb').read()):
            for s,x in coff(d):I.setdefault(l,{}).setdefault(s,(n.split('\\')[-1],)+x)
    pickle.dump(I,open(P,'wb'));return I
I=pickle.load(open(P,'rb')) if os.path.exists(P) else build()
if __name__=='__main__':
    for l in I:
        for s in I[l]:
            if re.search(sys.argv[1],s):
                m,v,sec,b,rel=I[l][s];print('##',l,s,m,sec,len(b))
                for a,t,ty in rel[:60]:print('    +%x %s'%(a-v,t))
