"""dis.py ADDR LEN OBJ LEAFSUB : retail disassembly beside the object's function (objdump), aligned with difflib on mnemonics+operands without addresses"""
import sys,os,struct,subprocess,re,difflib,tempfile
a=int(sys.argv[1],16); n=int(sys.argv[2]); o=sys.argv[3]; leaf=sys.argv[4]
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
for i in range(ns):
    vs,va,rs,rp=struct.unpack_from('<IIII',b,so+40*i+8)
    if va<=a-0x400000<va+max(vs,rs): d=b[rp+a-0x400000-va:][:n]
t=tempfile.mktemp(); open(t,'wb').write(d)
def clean(x): return [re.sub(r'\s+',' ',l.split('\t')[-1].split('<')[0]).strip() for l in x if re.match(r'\s*[0-9a-f]+:\t',l) and len(l.split('\t'))>2]
R=clean(subprocess.run(['objdump','-D','-b','binary','-m','i386','-M','intel','--adjust-vma=0x%x'%a,t],capture_output=True,text=True).stdout.splitlines()); os.unlink(t)
x=subprocess.run(['objdump','-d','-r','-M','intel',o],capture_output=True,text=True).stdout.split('\n'); O=[];on=0;rel=[]
for l in x:
    m=re.match(r'[0-9a-f]+ <(.*)>:$',l)
    if m and m[1].startswith('$L'): continue
    if m: on=leaf in m[1]
    elif on:
        c=clean([l])
        if c: O+=c
        elif 'dir32' in l or 'DISP32' in l or 'REL32' in l: O[-1]+='  ;'+l.split('\t')[-1].split(' ')[-1][:40]
O=[l for l in O if l!='']
nz=lambda s:re.sub(r'0x[0-9a-f]{5,}','X',s.split('  ;')[0]) if not re.match(r'(call|j)',s) else s.split(' ')[0]
for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,[nz(s) for s in R],[nz(s) for s in O],autojunk=False).get_opcodes():
    for k in range(max(i2-i1,j2-j1)):
        l=R[i1+k] if i1+k<i2 else ''; r=O[j1+k] if j1+k<j2 else ''; print(('  ' if tag=='equal' else '* ')+l[:44].ljust(46)+r[:90])
