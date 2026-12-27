"""copyrefs.py OBJ HOME SYMBOL-START: the references of a pick-any copy (names) beside the addresses Fable.exe has at the same offsets of HOME, with the names the tables know for them"""
import os,re,struct,subprocess,sys
o,h,s=sys.argv[1:4]; h=int(h,16); S=os.environ['S']+'/wt_coord/rebuild/oracles/'
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; b=pe+24+struct.unpack_from('<H',d,pe+20)[0]; SC=[struct.unpack_from('<IIII',d,b+40*i+8) for i in range(n)]
def rd(a):
    for vs,va,rs,rp in SC:
        if va<=a-0x400000<va+min(vs,rs): return struct.unpack_from('<I',d,a-0x400000-va+rp)[0]
A={}
for l in open(S+'self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): A.setdefault(int(q[0],16),set()).add(q[1])
B={}
for l in open(S+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    for x in q[1:3]:
        m=re.fullmatch('(?:0x)?([0-9A-Fa-f]{6,8})',x)
        if m: B.setdefault(q[0],set()).add(int(m[1],16)); break
t=subprocess.run(['llvm-objdump','-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout; on=False; base=0; c=0
for l in t.split('\n'):
    m=re.match(r'^([0-9a-f]+) <(.*)>:$',l)
    if m: on=m[2].startswith(s); base=int(m[1],16); c+=on
    m=re.match(r'\s+([0-9a-f]+):\s+IMAGE_REL_I386_(\w+)\s+(\S+)',l)
    if on and m:
        a=h+int(m[1],16)-base; v=rd(a); v=(v+a+4)&0xffffffff if m[2]=='REL32' else v
        k=B.get(m[3],set())|{x for x,y in A.items() if m[3] in y}; print('ok  ' if v in k else 'LOOK','%08x'%v,m[3][:110],'| home of the name:',','.join('%08x'%x for x in sorted(k)) or '-','| tables call the address',[y[:90] for y in A.get(v,[])][:2])
print('functions read',c)
