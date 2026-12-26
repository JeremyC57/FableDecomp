"""callsites.py DIR ADDR.. : for every direct call (E8/E9) of ADDR in Fable.exe that stands in a row compiled in r/DIR/e: the symbol that the row's object has at that very place (own function found by its bytes, relocations masked)"""
import sys,struct,re,os,subprocess,ast,bisect,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; D=L+'r/'+sys.argv[1]+'/e/'
exe=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
SE=[struct.unpack_from('<IIII',exe,so+40*i+8) for i in range(ns)]
def rd(a,n):
    r=a-0x400000
    for vs,va,rs,rp in SE:
        if va<=r<va+rs: return exe[rp+r-va:rp+r-va+n]
    return b''
def secs(p):
    b=open(p,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; so,cnt=struct.unpack_from('<II',b,8); st=so+18*cnt; nm={}
    i=0
    while i<cnt:
        o=so+18*i; q=b[o:o+8]; nm[i]=(q.rstrip(b'\0') if q[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0]).decode('latin-1'); i+=1+b[o+17]
    for k in range(n):
        h=20+40*k; sz,ro,rr=struct.unpack_from('<III',b,h+16); c=struct.unpack_from('<H',b,h+32)[0]
        if b[h:h+5]==b'.text': yield b[ro:ro+sz],[(struct.unpack_from('<IIH',b,rr+10*j)[0],nm.get(struct.unpack_from('<IIH',b,rr+10*j)[1])) for j in range(c)]
rows=sorted(int(f[:8],16) for f in os.listdir(D) if f.endswith('.cpp'))
own={}
for a in rows:
    p=D+'%08x.obj'%a
    if not os.path.exists(p): print('NO OBJECT %08x'%a); continue
    best=None
    for t,r in secs(p):
        x=bytearray(t); y=bytearray(rd(a,len(t)))
        for o,_ in r: x[o:o+4]=y[o:o+4]=b'\0'*4
        while x and x[-1] in (0xcc,0x90): x.pop(); y.pop()
        if x and x==y and (best is None or len(x)>best[0]): best=(len(x),dict(r))
    if best: own[a]=best
    else: print('NOT MATCHED %08x'%a)
for A in sys.argv[2:]:
    t=subprocess.run(['python3',S+'research/pe/who.py',A],capture_output=True,text=True).stdout; C={}
    for c in (int(x,16) for x in ast.literal_eval(re.search(r'calls (\[.*?\])',t)[1])):
        i=bisect.bisect_right(rows,c)-1
        if i<0: continue
        a=rows[i]
        if a in own and c<a+own[a][0]: C.setdefault(own[a][1].get(c-a+1),[]).append('%08x'%a)
    print(A)
    for k,v in C.items(): print('   ',k,len(v),'calls in',len(set(v)),'rows',*(sorted(set(v)) if len(set(v))<6 else []))
