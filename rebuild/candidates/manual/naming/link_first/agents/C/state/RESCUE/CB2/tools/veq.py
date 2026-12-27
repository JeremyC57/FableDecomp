"""veq.py KIT ROW REGEX [-d] FILE.. : compiles variants with the row's flags (tree wt_cb2_h, kit inc first, X2 more includes), compares the function REGEX with Fable.exe at ROW (relocation fields masked); -d prints both disassemblies side by side where they differ"""
import sys,os,subprocess,re,struct,difflib
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_h'; K,a,rx=sys.argv[1:4]; fs=sys.argv[4:]; dd='-d' in fs; fs=[f for f in fs if f!='-d']
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],S+'/lanes/CB2/r/%s/cmp'%K]; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C, capstone
x=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); A=int(a,16); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
H={}
for l in open(G+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); H[q[0]]=q[1].strip() if len(q)>1 else ''
def dis(b,base,rel=None):
    o=[]
    for i in md.disasm(b,base):
        s=i.mnemonic+' '+i.op_str
        if rel is not None:
            for r,n in rel.items():
                if i.address-base<=r<i.address-base+i.size: s=i.mnemonic+' '+re.sub(r'0x[0-9a-f]+$|(?<=\[)0x[0-9a-f]+(?=\])','@',i.op_str); s+=' ;'+n[:60]; break
        else:
            m=re.search(r'0x([0-9a-f]+)$',i.op_str)
            if i.mnemonic=='call' and m: s='call @ ;%s %s'%(m[1],H.get(m[1].zfill(8),'')[:50])
        if i.mnemonic[0]=='j':
            m=re.search(r'0x([0-9a-f]+)$',i.op_str); s=i.mnemonic+(' +%x'%(int(m[1],16)-base) if m else ' ?')
        o.append(s)
    return o
for f in fs:
    ob=f[:-4]+'.obj'
    if os.path.exists(ob): os.remove(ob)
    try: r=subprocess.run(['python3','-I',C.CC,f,ob]+C.fl(a)+['-IZ:%s/lanes/CB2/r/%s/inc'%(S,K)]+os.environ.get('X2','').split(),capture_output=True,text=True,cwd=G,env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G),timeout=int(os.environ.get("TO","70")))
    except subprocess.TimeoutExpired: print(os.path.basename(f),'TIMEOUT'); continue
    if not os.path.exists(ob):
        e=[re.sub(r'^Z:\S*\\','',l) for l in (r.stdout+r.stderr).split('\n') if ' error ' in l]; print(os.path.basename(f),'ERR',len(e)); [print('   ',l[:230]) for l in e[:6]]; continue
    d=open(ob,'rb').read(); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns
    def nm(o):
        if d[o:o+4]==b'\0\0\0\0': p=stb+struct.unpack_from('<I',d,o+4)[0]; return d[p:d.index(b'\0',p)].decode('latin1')
        return d[o:o+8].rstrip(b'\0').decode('latin1')
    i=0; hit=0
    while i<ns:
        s=nm(st+18*i); v,sec,ty,cl,aux=struct.unpack_from('<IhHBB',d,st+18*i+8)
        if cl==2 and sec>0 and re.search(rx,s):
            h=20+40*(sec-1); sz,rp,rr=struct.unpack_from('<III',d,h+16); nr,=struct.unpack_from('<H',d,h+32); b=bytearray(d[rp:rp+sz]); t=bytearray(x[A-0x400000:A-0x400000+sz]); rel={}
            t0=bytes(x[A-0x400000:A-0x400000+max(sz,700)])
            for j in range(nr):
                off,sy,ty=struct.unpack_from('<IIH',d,rr+10*j); rel[off]=nm(st+18*sy); b[off:off+4]=t[off:off+4]=b'\0'*4
            eq=b==t; hit=1; print(os.path.basename(f),'EQUAL' if eq else 'DIFF',sz,s[:90])
            if dd and not eq:
                n=dis(bytes(d[rp:rp+sz]),0x10000000,rel); q=dis(t0,A)
                e=next((k for k,z in enumerate(q) if z.startswith('int3')),len(q)); q=q[:e]; key=lambda z:z.split(' ;')[0]
                for l in difflib.ndiff([key(z) for z in q],[key(z) for z in n]):
                    if l[0]!='?': print('   ',l[:110])
                print('   retail calls:',[z.split(' ;')[1] for z in q if z.startswith('call @')]); print('   our calls:',[z.split(' ;')[1] for z in n if z.startswith('call') and ' ;' in z])
        i+=1+aux
    if not hit: print(os.path.basename(f),'no function',rx)
