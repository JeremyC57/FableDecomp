"""aligncheck.py OBJDIR : own function's section of ADDR.obj aligned to 1 although Fable.exe has it at a multiple of 16 behind CC/90 filling (C_WSCRIPT_1, 29 Dec: a trailing optimize("s") catches a template row). Reads own names from self_symbols/HEAD Leaf lines beside the object by the row's stage text (argument 2: source folder)."""
import sys,os,re,glob,struct
S='/tmp/claude-0/s/912842151751/scratchpad'; E=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
def align(o,name):
    b=open(o,'rb').read(); n,sy,ns=struct.unpack_from('<HxxxxII',b,2); st=sy+18*ns
    i=0; r=None
    while i<ns:
        e=b[sy+18*i:sy+18*i+18]; nm=e[:8]; s=b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0] if nm[:4]==b'\0'*4 else nm.rstrip(b'\0')
        if s.decode('latin1')==name:
            k=struct.unpack_from('<h',e,12)[0]
            if k>0: c=struct.unpack_from('<I',b,20+40*(k-1)+36)[0]; r=1<<(((c>>20)&15)-1) if (c>>20)&15 else 16
        i+=1+e[17]
    return r
d,src=sys.argv[1:3]; bad=n=0; miss=[]
for f in sorted(glob.glob(src+'/**/*.cpp',recursive=True)):
    a=f[-12:-4]; o='%s/%s.obj'%(d,a)
    if not re.match('[0-9a-f]{8}$',a) or not os.path.exists(o): continue
    m=re.search(r'^// Leaf: *(\S+)',open(f,errors='replace').read(),re.M)
    al=align(o,m[1]) if m else None
    if al is None: miss.append(a); continue
    n+=1; v=int(a,16)-0x400000
    if al==1 and v%16==0 and E[v-1] in (0xcc,0x90): bad+=1; print('ALIGN',a,m[1][:90])
print('ALIGNCHECK read',n,'wrong',bad,'not read',len(miss),miss[:8])
