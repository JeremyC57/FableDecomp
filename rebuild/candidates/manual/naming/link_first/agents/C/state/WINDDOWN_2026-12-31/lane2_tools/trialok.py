"""trialok.py KIT ROW.. : main, 2026-12-28 22:20 (C_NR3P3_2). try1.py compares a row with HEAD's raw object; two rows name a table where HEAD's text names a cursor 8 bytes into it, and only the addend inside
the relocation changes. Such a row passes when (1) it is one of the rows named here, (2) r/KIT/trial.ok holds the line of the trial (try.out) word for word, (3) thincheck.py says EQUAL for it (all bytes and
the target of every relocation) on an object that is not older than the text and has the function of the trial's object, and (4) every reference to the table goes to its address. Exit code 0 only when every ROW passes."""
import sys,re,os,struct,subprocess
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import unw
ROWS={'C_NR3P3_2':{'009be530':('GD3DFormats',0x0129ba40),'009e3620':('GD3DFormats',0x0129ba40)},
 'C_ONE_13':{a:('?RegisteredComponentDefaults@CAnimationEntry@@2',0x013b8c38) for a in '005e0300 00669cb0 00738980 0085ad30 00867f60 00867fe0 008c7b30'.split()}}   # main, 2026-12-31
# main, 2026-12-31: a function that has calls too: the one other target it may have, name and address; a third name stops. The two rows of C_NR3P3_2 were not shown to still pass with this text: the kit has landed and its objects are gone
CALL={'C_ONE_13':('?LowerBound@?$CVectorMap@W4EAnimComponent@@',0x005dfa50)}
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; K=sys.argv[1]; R=L+'r/%s/'%K; bad=0
rd=lambda p:open(p,errors='replace').read().split('\n') if os.path.exists(p) else []
def fn(p,name):   # bytes and relocations of one function
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0; N={}
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); N[i]=(q.decode('latin-1'),struct.unpack_from('<h',b,o+12)[0]); i+=1+b[o+17]
    s=[s for q,s in N.values() if s>0 and (q==name or len(name)==80 and q.startswith(name))]   # thincheck.py prints 80 letters of the name; a cut name counts only when one function has it
    if len(s)!=1: return None
    s=s[0]; h=20+40*(s-1); sz,ptr,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
    return b[ptr:ptr+sz],[(struct.unpack_from('<I',b,rp+10*j)[0],N[struct.unpack_from('<I',b,rp+10*j+4)[0]][0]) for j in range(nr)]
def exe(a):
    b=open(L+'../../dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
    for i in range(struct.unpack_from('<H',b,pe+6)[0]):
        vs,va,rs,rp=struct.unpack_from('<IIII',b,so+40*i+8)
        if va+0x400000<=a<va+0x400000+rs: return struct.unpack_from('<I',b,rp+a-0x400000-va)[0]
def why(a):
    if unw.parent(K,a): return unw.look(K,a)   # main, 2026-12-29 (C_NTEXT_10): the trial has no line for an unwind row; it passes only when both readers of Fable.exe say EQUAL
    if a not in ROWS.get(K,{}): return 'no row that may use trial.ok'
    t=[l for l in rd(R+'try.out') if l.startswith(a+' ')]; k=[l for l in rd(R+'trial.ok') if l.startswith(a+' ')]
    if len(t)!=1 or k!=t: return 'the line of the trial does not stand in trial.ok'
    c,e=R+'cc/new/%s.obj'%a,R+'e/%s.obj'%a
    if not os.path.exists(c) or os.path.getmtime(c)<os.path.getmtime(R+'e/%s.cpp'%a): return 'no new object in cc/new'
    q=[l for l in subprocess.run(['python3',L+'tools/thincheck.py',K,a],capture_output=True,text=True).stdout.split('\n') if re.match(r'\w+ %s '%a,l)]
    if len(q)!=1 or not q[0].startswith('EQUAL %s '%a): return 'thincheck: '+(q or ['no line'])[0]
    n=q[0].split()[-1]; f=fn(c,n)
    if f is None: return 'the function does not stand once in cc/new: '+n
    if f!=fn(e,n): return 'cc/new has another function than the trial'
    nm,ad=ROWS[K][a]; cn,cd=CALL.get(K,(None,None)); g=[]
    for o,s in f[1]:
        v=int(a,16)+o; add=struct.unpack_from('<I',f[0],o)[0]
        if s.startswith(nm) or (K!='C_ONE_13' and nm in s): x=(exe(v)-add)&0xffffffff; g.append(x)
        elif cn and s.startswith(cn):
            x=(v+4+exe(v)-add)&0xffffffff
            if x!=cd: return 'the call at %s goes to %s, not to %s'%(hex(v),hex(x),hex(cd))
            continue
        else: return 'a third target: %s'%s
        if x!=ad: return 'a target is not %s: %s'%(nm,hex(x))
    if not g: return 'no reference to '+nm
for a in sys.argv[2:]:
    w=why(a); bad+=w is not None; print('TRIALOK',a,'passes' if w is None else 'STOP: '+w)
sys.exit(bool(bad) or len(sys.argv)<3)
