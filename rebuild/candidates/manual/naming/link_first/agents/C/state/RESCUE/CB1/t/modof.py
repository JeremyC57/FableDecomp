"""modof.py NAME...: the modules (objects) of Ego_r.pdb and FableWin.pdb whose symbol stream holds a procedure record of NAME (Class::Fn or decorated)"""
import os,struct,sys
S=os.environ['S']; P=S+'/pdb/debug tlc/'
def open_pdb(f):
    b=open(f,'rb').read(); ps,_,np,ds,_,dp=struct.unpack('<6I',b[32:56]); pg=lambda n:b[n*ps:n*ps+ps]; n=lambda z:(z+ps-1)//ps
    k=n(4*n(ds)); m=b''.join(pg(x) for x in struct.unpack('<%dI'%k,b[52:52+4*k]))
    if 4*n(ds)<=ps and k==1: m=pg(dp)
    dl=struct.unpack('<%dI'%n(ds),m[:4*n(ds)]); d=b''.join(pg(x) for x in dl)[:ds]
    ns=struct.unpack('<I',d[:4])[0]; sz=struct.unpack('<%dI'%ns,d[4:4+4*ns]); o=4+4*ns; out=[]
    for z in sz:
        if z in(0,0xffffffff): out.append(b''); continue
        q=struct.unpack('<%dI'%n(z),d[o:o+4*n(z)]); o+=4*n(z); out.append(b''.join(pg(x) for x in q)[:z])
    return out
for k in('Ego_r','FableWin'):
    try: st=open_pdb(P+k+'.pdb')
    except Exception as e: print(k,'cannot be read',e); continue
    dbi=st[3]; ver=struct.unpack_from('<iII',dbi,0); mz=struct.unpack_from('<I',dbi,24)[0]; o=64; end=64+mz; mods=[]
    while o<end:
        sn=struct.unpack_from('<H',dbi,o+34)[0]; sy=struct.unpack_from('<I',dbi,o+36)[0]; e=dbi.index(b'\0',o+64); nm=dbi[o+64:e]; e2=dbi.index(b'\0',e+1); mods.append((nm.decode('latin1'),sn,sy)); o=(e2+1+3)&~3
    print(k,'modules',len(mods))
    for w in sys.argv[1:]:
        r=[m[0].split('\\')[-1] for m in mods if m[1]!=0xffff and w.encode()+b'\0' in st[m[1]]]
        print('  ',w,len(r),r[:12])
