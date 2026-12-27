# ehflags.py LIST: check each evidence address of an /EHsc list against Fable.exe
import os,re,sys,struct,collections,csv,glob
S=os.environ['S']; d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def at(a,k):
    a-=0x400000
    for vs,va,rs,rp in sec:
        if va<=a<va+max(vs,rs): return d[a-va+rp:a-va+rp+k]
    return b''
def tgt(a):
    b=at(a,5); return a+5+struct.unpack('<i',b[1:])[0] if len(b)==5 and b[0] in (0xE8,0xE9) else None
L=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
bad=0; par=collections.Counter()
for r,p,name,ev in L:
    par[p]+=1; ok=[]; a=int(r,16)
    for m in re.finditer(r'(call|jmp) ([0-9a-f]{6,8})\b',ev):
        q=int(m[2],16); b=at(q,1); t=tgt(q); ok.append(t==a and b==(b'\xe8' if m[1]=='call' else b'\xe9'))
    for m in re.finditer(r'calls 0x([0-9a-f]+) at 0x([0-9a-f]+)',ev):
        ok.append(tgt(int(m[2],16))==int(m[1],16) and 0<=int(m[2],16)-a<64)
    if not ok or not all(ok): print('LOOK',r,p,name[:70],'|',ev[:160],ok); bad+=1
print('rows',len(L),'distinct',len({x[0] for x in L}),'to look at',bad,'parents',len(par))
import subprocess
for p,c in sorted(par.items()):
    fl=subprocess.run("grep -rhE '%s' rebuild/oracles/*.tsv | grep -oE '/EH[a-z]*' | sort | uniq -c | head -3"%p,shell=True,capture_output=True,text=True).stdout.split()
    if p=='-': print('- (no parent named)',c,'LOOK AT'); continue
    b=at(int(p,16),12).hex(); print(p,c,'flag',fl,'frame','yes' if b.startswith('6aff') or '64a1' in b else 'no '+b)
