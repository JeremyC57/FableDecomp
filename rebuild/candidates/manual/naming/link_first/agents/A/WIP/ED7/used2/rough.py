"""rough.py : GetAllThingsInRoughArea of 0x0063E6F0 against Fable.exe 0x0063FAE0 on random maps; the map list, the clipping and the filter are stand-ins with written-down arguments"""
import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); from deep import *; import collections
n=[l.rstrip('\n').split('\t')[11] for l in open(os.environ['L']+'/helpers/diff.tsv') if l.split('\t')[2]=='0063fae0'][0]; c=Copy('0063e6f0',n,False); print('nobody',c.nobody); G=lambda u,a,k:struct.unpack('<%dI'%k,u.mem_read(a,4*k)); D=collections.Counter(); reach=collections.Counter(); muts=0
def case(seed):
    R=random.Random(seed); a=[DATA+0x1000]; mem={}
    def al(k): p=a[0]; a[0]+=(k+15)&~15; return p
    tool,area,flt,lst=al(0x40),al(16),al(16),al(16); nm=R.choice([0,1,2,3]); arr=al(4*nm+4); ml=R.choice([0,1,2,4,5]); maps=[]; things=[al(0x80) for _ in range(8)]; who=[al(0x60) for _ in range(10)]
    for i,w in enumerate(who): mem[w]=W4(i,things[i%8])+b'\0'*0x44+W4(R.choice([0,0,0,7,99]))
    for t in things: mem[t]=b'\x11'*0x6c+W4(R.choice([7,7,7,0xff,3,0xf8]))
    for _ in range(nm):
        m,ly,gr=al(0x40),al(0x14*6),al(0xc*6); maps.append(m); L=b''; Q=b''
        for k in range(6):
            w=R.randrange(16,18); cells=al(4*w*17); cs=[]
            for _ in range(w*17):
                h=0
                for _ in range(R.choice([0,0,0,1,2])): nd=al(8); mem[nd]=W4(R.choice(who),h); h=nd
                cs.append(h)
            mem[cells]=W4(*cs); L+=W4(R.randrange(99),w,1,2,3); Q+=W4(cells,5,6)
        mem[ly]=L; mem[gr]=Q; mem[m]=W4(0,ly,0,0,0,gr,0,0)
    mem[arr]=W4(*maps,0) ; mem[tool]=W4(1,2,3,arr,arr+4*nm,arr+4*nm+4,0,0); mem[area]=W4(1,2,3,4); mem[flt]=W4(DATA+0x300,DATA+0x310); mem[lst]=W4(al(16)); nd=struct.unpack('<I',mem[lst])[0]; mem[nd]=W4(nd,nd,0); mem[0x13ba848]=W4(ml); mem[0x13b89a8]=W4(R.randrange(50),R.randrange(50),R.choice([0,5,98]))
    boxes=[W4(x,y,x+R.choice([0,1,3,6,10]),y+R.choice([0,1,2,7,10])) for x,y in ((R.randrange(0,6),R.randrange(0,6)) for _ in range(4))]; yes=[R.random()<.7 for _ in range(64)]; st={'c':0,'f':0}
    def getmaps(u,ar,cx): return (ar,G(u,ar[1],3)),0xA5
    def clip(u,ar,cx): b=boxes[st['c']%4]; st['c']+=1; u.mem_write(ar[0],b); return ar[1:],ar[0]
    def filt(u,ar,cx): r=yes[st['f']%64]; st['f']+=1; return ar,0xCCCCCC00|r
    def start(e,b): st['c']=st['f']=0; return run(e,b,mem,[area,flt,lst],tool,0,400000,{0x49c6f0:('maps',2,lambda u,ar,cx:((ar[0],),0xA5)),0x49c700:('clip',3,clip),0x6a76a0:('filter',1,filt)})
    return start
def red(x): return dict(x,eax=0)     # void function
for s in range(150):
    f=case(s); x=f(0x63fae0,{}); y=f(c.entry,c.blob); 
    if x['err'] or not x['end']: print('home broken',s,x['err'],x['log'][-2:]); break
    for e in x['log']: reach[e[0]]+=1
    d=diff(red(x),red(y)); D[','.join(d) or 'same']+=1
print(dict(D),dict(reach))
# planted mistakes in the copy: one byte of an instruction changed; how many does the comparison find
blob=next(iter(c.blob.items())); b0,code=blob; R=random.Random(1); ins=[i for i in MD.disasm(code,0)]; bad=0; tot=0; left=[]
fs=[(case(s),) for s in range(60)]; ref=[red(f[0](0x63fae0,{})) for f in fs]
for i in ins:
    b=bytearray(code); b[i.address:i.address+i.size]=b'\x90'*i.size; tot+=1
    hit=any(diff(r,red(f[0](c.entry,{b0:bytes(b)}))) for r,f in zip(ref,fs)); bad+=hit
    if not hit: left.append('%x %s %s'%(i.address,i.mnemonic,i.op_str))
print('instructions left out',tot,'found',bad,'left',left)
