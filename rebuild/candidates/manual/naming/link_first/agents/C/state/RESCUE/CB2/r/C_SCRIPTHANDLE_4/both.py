import struct,re,subprocess,bisect,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/'
b=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
vs,va,rs,rp=struct.unpack_from('<IIII',b,so+8); t=b[rp:rp+rs]; B=0x400000+va; n={0x6e7ab0:[],0x6e7b80:[]}
i=t.find(b'\xe8')
while i>=0 and i+5<=len(t):
    d=(B+i+5+struct.unpack_from('<i',t,i+1)[0])&0xffffffff
    if d in n: n[d].append(B+i)
    i=t.find(b'\xe8',i+1)
F={}
for p in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split():
    m=re.search(r'_([0-9a-f]{8})\.cpp$',p)
    if m: F[int(m[1],16)]=p
K=sorted(F); left={l.split('\t')[0] for l in open(S+'lanes/CB2/r/C_SCRIPTHANDLE_4/MOVIE_LEFT.tsv')}
C={}
for k,v in n.items():
    for x in v: a=K[bisect.bisect_right(K,x)-1]; C.setdefault(a,{0x6e7ab0:0,0x6e7b80:0})[k]+=1
for a,c in sorted(C.items()):
    if c[0x6e7ab0] and c[0x6e7b80] and '%08x'%a not in left:
        s=open(W+F[a],errors='replace').read(); d=re.findall(r'#define (\w*(?:MOVIE|PASS3|CCOUNTED)\w*)',s); print('%08x'%a,c[0x6e7ab0],c[0x6e7b80],os.path.basename(F[a])[:50],'shared' if 'CScriptGameResourceObjectMovieBase.h' in s else 'local' if re.search('MovieBase',s) else '-',d,'DECL' if re.search(r'template\s*<>\s*[^\n]*CCountedPointer<[^\n]*MovieBase[^\n]*~[^\n]*;',s) else '')
