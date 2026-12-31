import sys,struct,re,subprocess,os,glob
# refpre.py LIST OBJDIR : LIST = ADDR<tab>symbol (perhaps cut off); every reference to the symbol(s) that begin so, but .debug$F
S=os.environ['S'];O=sys.argv[2];al={'00a8b990','009cda70'}
par={}
def obj(a):
    p=O+'/'+a+'.obj'
    if os.path.exists(p): return p
    f=subprocess.run(['git','ls-files','rebuild/src/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
    m=re.search(r'include "\.\./src/.*_([0-9a-f]{8})\.cpp"',open(f).read());return O+'/'+m.group(1)+'.obj'
ok=bad=0
for l in open(sys.argv[1]):
    a,s=l.rstrip('\n').split('\t');a=a.lower();b=open(obj(a),'rb').read();n=struct.unpack_from('<H',b,2)[0];so,ns=struct.unpack_from('<II',b,8);st=so+18*ns
    nm=lambda o:b[o:o+8].rstrip(b'\0').decode('latin1') if b[o:o+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0].decode('latin1')
    ix={};i=0
    while i<ns:
        o=so+18*i;x=nm(o)
        if x.startswith(s) and struct.unpack_from('<h',b,o+12)[0]>0: ix[i]=x
        i+=1+b[o+17]
    r={}
    for k in range(n):
        h=20+40*k;name=b[h:h+8].rstrip(b'\0').decode();pr=struct.unpack_from('<I',b,h+24)[0];nr=struct.unpack_from('<H',b,h+32)[0]
        for j in range(nr):
            q=struct.unpack_from('<I',b,pr+10*j+4)[0]
            if q in ix and name!='.debug$F': r[name]=r.get(name,0)+1
    if ix and not r: ok+=1
    else: bad+=1;print(a,s[:60],'definitions',len(ix),'refs',r)
print('unused',ok,'other',bad)
