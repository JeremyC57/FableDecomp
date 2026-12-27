"""rawname.py FOLDER LST: the own symbol (Leaf / self_symbols) of every row looked up in the raw streams of the three PDB files, beside the row's `Name:`/`Identity:` line. Streams are put together from the MSF pages first, so a name across a page break is found."""
import os,re,sys,struct
L=os.environ['L']; S=os.environ['S']; D=L+'/v12/'+sys.argv[1]+'/'; P=S+'/pdb/debug tlc/'
def streams(f):
    b=open(f,'rb').read(); assert b[:24]==b'Microsoft C/C++ MSF 7.00'
    ps,_,np,ds,_,dp=struct.unpack('<6I',b[32:56]); pg=lambda n:b[n*ps:n*ps+ps]
    n=lambda z:(z+ps-1)//ps
    m=pg(dp); dl=struct.unpack('<%dI'%n(ds),m[:4*n(ds)]) if 4*n(ds)<=ps else None
    if dl is None:
        k=n(4*n(ds)); m=b''.join(pg(x) for x in struct.unpack('<%dI'%k,b[52:52+4*k])); dl=struct.unpack('<%dI'%n(ds),m[:4*n(ds)])
    d=b''.join(pg(x) for x in dl)[:ds]; ns=struct.unpack('<I',d[:4])[0]; sz=struct.unpack('<%dI'%ns,d[4:4+4*ns]); o=4+4*ns; out=[]
    for z in sz:
        if z in(0,0xffffffff): continue
        q=struct.unpack('<%dI'%n(z),d[o:o+4*n(z)]); o+=4*n(z); out.append(b''.join(pg(x) for x in q)[:z])
    return b'\0'.join(out)
T={k:streams(P+k+'.pdb') for k in('Ego_r','FableWin')}
# the page directory of Ego_d.pdb covers only 34 MB of the 270 MB file, so that file is read as it lies on disk; a name cut by a page end is found by its first part at the end of a 1024-byte page
T['Ego_d']=open(P+'Ego_d.pdb','rb').read()
print({k:len(v) for k,v in T.items()})
SS={}
for l in open(S+'/wt_coord/rebuild/oracles/self_symbols.tsv',encoding='utf-8'): q=l.split('\t'); SS.setdefault(q[0],q[1])
for a in open(sys.argv[2]).read().split():
    f=D+'src/%s.cpp'%a
    if not os.path.exists(f): print(a,'no draft'); continue
    t=open(f,encoding='latin-1').read(); m=re.search(r'^// Leaf: *(\S+)',t,re.M); s=m[1] if m else SS.get(a,'?')
    def cut(v,s):
        s=s.encode()+b'\0'; i=v.find(s[:12])
        while i>=0:
            k=1024-i%1024
            if k<len(s) and v[i:i+k]==s[:k]: return True
            i=v.find(s[:12],i+1)
    has=lambda s:[k if v.find(s.encode()+b'\0')>=0 else k+'(cut)' for k,v in T.items() if v.find(s.encode()+b'\0')>=0 or (k=='Ego_d' and cut(v,s))]
    h=has(s); e=''
    if s.startswith('??_G'): e=' | ??_E: '+' '.join(has('??_E'+s[4:]))
    if s.startswith('??_E'): e=' | ??_G: '+' '.join(has('??_G'+s[4:]))
    g=re.findall(r'^// ((?:Name|Identity)[^\n]*)',t,re.M)
    c=' '.join(g); said={k for k in T if k in c}
    if re.search(r'[Bb]oth PDB',c): said|={'Ego_r','FableWin'}
    print('ok ' if (said=={x.replace('(cut)','') for x in h}) else 'DIFF',a,'raw:',' '.join(h) or '-',e,'| said:',' '.join(sorted(said)) or '-','|',c[:110],'|',s[:80])
