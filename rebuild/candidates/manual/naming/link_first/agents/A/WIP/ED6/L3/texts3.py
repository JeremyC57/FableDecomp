"""texts3.py : the texts of C_ONE_LEFT3 into w/LEFT3 (repeatable): the trial scripts of L3, then the five rows where only the test changes, the thin row 0059b79a"""
import os,glob,shutil,subprocess
S=os.environ['S']; K=S+'/keep/ED6/L3/'; R=S+'/lanes/ED2/snap/'; D='w/LEFT3/'; shutil.rmtree(D+'rebuild',ignore_errors=True); os.makedirs(D,exist_ok=True)
rows=set(); hdr={}
for s,d in (('f','f1'),('e1','e1'),('e2','e2'),('e3','e3'),('e5','e5'),('c3','c3'),('h','h2'),('o','o1'),('p','p1')):
    subprocess.check_call(['python3',K+s+'.py'],stdout=subprocess.DEVNULL)
    for p in glob.glob('w/%s/rebuild/src/compiled/*/*/*.cpp'%d): 
        q=p.split('/',2)[2]
        if open(p,'rb').read()==open(R+q,'rb').read(): print('as HEAD',d,q); continue
        a=p[-12:-4]; assert a not in rows,a; rows.add(a); os.makedirs(os.path.dirname(D+q),exist_ok=True); shutil.copyfile(p,D+q)
    for p in glob.glob('w/%s/rebuild/include/**/*.h'%d,recursive=True):
        q=p.split('/',2)[2]
        if open(p,'rb').read()!=open(R+q,'rb').read(): assert q not in hdr,q; hdr[q]=d; os.makedirs(os.path.dirname(D+q),exist_ok=True); shutil.copyfile(p,D+q)
TO='0066fc90 00449d90 00449f90 0083c800 0083ca90 01215020'.split(); rows|=set(TO)|{'0059b79a'}
# the unwind row of 0x00C3DB80: the comment behind its #include on a line of its own, so that the tools see a row without code
q='rebuild/src/compiled/01/21/global_Unwind01215000_01215000.cpp'; b=open(R+q,'rb').read(); i='#include "../src/compiled/00/c3/CCodaContext_Create3DSource_00c3db80.cpp"'; o=(i+'   // the landed parent 0x00C3DB80 (no code of its own)').encode(); assert b.count(o)==1
nl=b'\r\n' if b'\r\n' in b else b'\n'; os.makedirs(D+q[:q.rindex('/')],exist_ok=True); open(D+q,'wb').write(b.replace(o,b'// The landed parent 0x00C3DB80 (no code of its own):'+nl+i.encode())); rows.add('01215000')
# three rows whose unused helpers held a 95-byte copy of 0x00477428, vector<float>'s copy constructor: declared only
for a in '0088a410 0088a440 0088a700'.split():
    p=glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; b=open(p,'rb').read(); i=b.index(b'#define '); nl=b'\r\n' if b'\r\n' in b else b'\n'; q=p[len(R):]; os.makedirs(os.path.dirname(D+q),exist_ok=True)
    open(D+q,'wb').write(b[:i]+b'#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY'+nl+b[i:]); rows.add(a)
# four unwind rows of 0x00C3DFD0 had a number of the compiler as name ($L1205 ..), which is another one in the larger unit: the name of their function, as the other unwind rows have
for a,l in (('01215080','$L1205'),('0121508b','$L1206'),('01215096','$L1207'),('012150a1','$L1208')):
    p=glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; b=open(p,'rb').read(); o=b'// Leaf: '+l.encode(); assert b.count(o)==1; q=p[len(R):]; os.makedirs(os.path.dirname(D+q),exist_ok=True)
    open(D+q,'wb').write(b.replace(o,b'// Leaf: ?Create@CCodaContext@@QAE_NPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z')); rows.add(a)
rows|=set('00c33100 00c3cea0 00c3d970'.split())   # thin rows over 0x00C3DDE0 and 0x00C3DB80, whose unit is that of 0x00C3DFD0 now: same text, another object
# 0x00429CFB left the kit: 0x005FF190 reaches a copy of operator++ in another form (62 bytes) through operator[] and insert_unique, so the name needs the cure of that chain first
os.remove(glob.glob(D+'rebuild/src/compiled/*/*/*_00429cfb.cpp')[0]); rows.remove('00429cfb')
open(D+'rows','w').write('\n'.join(sorted(rows))+'\n'); print(len(rows),'rows; headers',hdr)
