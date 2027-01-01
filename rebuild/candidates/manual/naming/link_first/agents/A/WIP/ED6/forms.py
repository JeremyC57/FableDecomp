"""forms.py STAGE : all forms of CBasicString<char>::Compare and ::operator==(const CBasicString&) over the full object set lp5 with the stage's new objects in place of its rows"""
import os,sys,glob,hashlib,collections
src=open(os.environ['S']+'/keep/ED6/cmp3.py').read().replace('\nmain()\n','\n'); exec(src); st=sys.argv[1]; O='??8?$CBasicString@D@@QBE_NABV0@@Z'; new={p[-12:-4]:p for p in glob.glob(st+'/on/obj/*.obj')}
for p in sys.argv[2:]: new[p[-12:-4]]=p
R={n:collections.defaultdict(list) for n in(C,O)}; P={os.path.basename(p)[:8]:p for p in glob.glob(S+'/lanes/LK2/lp5/obj/*.obj')}; P.update(new); ref=collections.defaultdict(set)
for a,p in P.items():
    b=open(p,'rb').read()
    if C.encode() not in b and O.encode() not in b: continue
    f=funcs(p)
    for n in R:
        if n in f: R[n][(f[n][0],len(f[n][1]),hashlib.sha1(f[n][1]).hexdigest()[:8],tuple(r for _,r in f[n][2]))].append(a)
for n in R:
    print(n,len(R[n]),'form(s)'); [print('   selection %s, %d bytes, sha1 %s, calls %s: %d objects'%(*k[:3],list(k[3]),len(v)),*(v if len(v)<12 else v[:3]+['..'])) for k,v in sorted(R[n].items(),key=lambda x:-len(x[1]))]
print('objects',len(P),'of them from the stage',len(new))
