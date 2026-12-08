# rc.py <obj> <leafsym> <hexaddr> [len]: compare the leaf's bytes with retail, relocation fields masked (4 bytes each).
# Prints EQ or the first differing offset and a short side-by-side disassembly.
import sys,os,struct,subprocess
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline')
import reloc_identity as RI
obj,sym,addr=sys.argv[1:4]; addr=int(addr,16)
secs,syms=RI.coff_read(obj)
s=[v for v in syms.values() if v['name']==sym and v['sec']>0]
if not s: print('NOLEAF', [v['name'] for v in syms.values() if v['sec']>0][:8]); sys.exit(2)
sec=secs[s[0]['sec']-1]; off=s[0].get('value',0)
d=sec['data'][off:]
f=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',f,0x3c)[0]; n=struct.unpack_from('<H',f,pe+6)[0]; so=struct.unpack_from('<H',f,pe+20)[0]; st=pe+24+so
def rd(va,k):
  rva=va-0x400000
  for i in range(n):
    q=st+40*i; vs,va_,rs,rp=struct.unpack_from('<IIII',f,q+8)
    if va_<=rva<va_+max(vs,rs): return f[rp+rva-va_:rp+rva-va_+k]
L=int(sys.argv[4]) if len(sys.argv)>4 else len(d)
r=rd(addr,max(L,len(d)))
mask=set()
for o in sec['relocs']:
  if o>=off: mask.update(range(o-off,o-off+4))
diff=[i for i in range(len(d)) if i not in mask and (i>=len(r) or d[i]!=r[i])]
if not diff and len(d)==L: print('EQ',len(d)); sys.exit(0)
print('DIFF ours=%d retail=%d first=%s'%(len(d),L,hex(diff[0]) if diff else 'len'))
def dis(b,base):
  p=subprocess.run(['llvm-objdump','-d','-M','intel','--no-show-raw-insn','-b','binary','-m','i386','--triple=i386','/dev/stdin'],input=b,capture_output=True)
  return p.stdout.decode()
open((__import__('os').environ.get('SCR','/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch'))+'/o.bin','wb').write(d); open((__import__('os').environ.get('SCR','/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch'))+'/r.bin','wb').write(r[:L])
sys.exit(1)
