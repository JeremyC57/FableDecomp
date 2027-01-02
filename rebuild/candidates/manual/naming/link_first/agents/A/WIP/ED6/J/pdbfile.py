"""pdbfile.py: mangled public name -> (object, source file, first line, last line) from FableWin.pdb and Ego_r.pdb; writes w/J/PDBFILE.pkl"""
import os,sys,struct,bisect,pickle,collections
S=os.environ['S']; sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb'); import msf
OUT={}
for k in('FableWin.pdb','Ego_r.pdb'):
    ns,out,read=msf.streams(S+'/pdb/debug tlc/'+k); d=read(3); sym=struct.unpack_from('<H',d,20)[0]; mi,sc=struct.unpack_from('<II',d,24); p=64; M=[]; L={}; names=None
    for q in range(5,ns):
        if out[q][0]>12:
            h=read(q)
            if h[:4]==b'\xfe\xef\xfe\xef': names=h; break
    while p<64+mi:
        ms,sy,c11,c13=struct.unpack_from('<HIII',d,p+34); q=p+64; n1=d.index(b'\0',q); n2=d.index(b'\0',n1+1); M.append(d[q:n1].decode('latin1').replace('/','\\').rsplit('\\',1)[-1]); p=(n2+4)&~3
        if ms==0xffff or not c13: continue
        m=read(ms); C=m[sy+c11:sy+c11+c13]; i=0; chk=b''; B=[]
        while i+8<=len(C):
            t,ln=struct.unpack_from('<II',C,i); b=C[i+8:i+8+ln]; i+=8+((ln+3)&~3)
            if t==0xF4: chk=b
            elif t==0xF2:
                off,seg,fl,cb=struct.unpack_from('<IHHI',b,0); j=12
                while j<len(b):
                    f,nl,cbb=struct.unpack_from('<III',b,j); z=[struct.unpack_from('<I',b,j+16+8*x)[0]&0xffffff for x in range(nl)]; B.append((seg,off,f,z[0],z[-1])); j+=cbb
        for seg,off,f,a,z in B:
            no=struct.unpack_from('<I',chk,f)[0]; fn=names[12+no:names.index(b'\0',12+no)].decode('latin1').rsplit('\\',1)[-1]; L.setdefault((seg,off),(fn,a,z))
    b=64+mi; step=28 if struct.unpack_from('<I',d,b)[0]==0xF12EBA2D else 32; C=sorted((s,o,z,i) for s,_,o,z,_,i in (struct.unpack_from('<HHiiIH',d,q) for q in range(b+4,b+sc-step+1,step)))
    G=read(sym); R=collections.defaultdict(list); o=0
    while o<len(G)-4:
        l,t=struct.unpack_from('<HH',G,o)
        if t==0x110e:
            fl,off,s=struct.unpack_from('<IIH',G,o+4); nm=G[o+14:G.index(b'\0',o+14)].decode('latin1')
            i=bisect.bisect_right(C,(s,off,1<<40,0))-1
            if fl&2 and i>=0 and C[i][0]==s and C[i][1]<=off<C[i][1]+C[i][2]: R[nm].append((M[C[i][3]],)+L.get((s,off),('-',0,0)))
        o+=l+2
    OUT[k]=dict(R); print(k,len(R),'functions',sum(any(x[1]!='-' for x in v) for v in R.values()),'with lines')
pickle.dump(OUT,open('w/J/PDBFILE.pkl','wb'))
