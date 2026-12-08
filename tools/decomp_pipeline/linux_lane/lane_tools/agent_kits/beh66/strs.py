# strs.py <hexaddr> <len>: retail push-imm32 string literals and constant operands inside a function (in order), and the instruction stream hash without addresses.
import sys,struct,subprocess,os,re,hashlib
a=int(sys.argv[1],16); n=int(sys.argv[2])
f=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',f,0x3c)[0]; ns=struct.unpack_from('<H',f,pe+6)[0]; so=struct.unpack_from('<H',f,pe+20)[0]; sec=pe+24+so
def rd(va,k):
  rva=va-0x400000
  for i in range(ns):
    s=sec+40*i; vs,va_,rs,rp=struct.unpack_from('<IIII',f,s+8)
    if va_<=rva<va_+max(vs,rs): return f[rp+rva-va_:rp+rva-va_+k]
  return None
out=subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn',f'--start-address={a:#x}',f'--stop-address={a+n:#x}',os.environ['FABLE_EXE']],capture_output=True,text=True).stdout
lits=[];norm=[]
for l in out.splitlines():
    m=re.match(r'\s*[0-9a-f]+:\s+(.*)',l)
    if not m: continue
    ins=m.group(1)
    for h in re.findall(r'0x(1[23][0-9a-f]{5})\b',ins):
        b=rd(int(h,16),64)
        s=b.split(b'\0')[0] if b else b''
        lits.append(s.decode('latin1') if s and all(32<=c<127 for c in s) and len(s)>3 else '0x'+h)
    norm.append(re.sub(r'0x[0-9a-f]+','N',ins))
print(hashlib.md5('\n'.join(norm).encode()).hexdigest()[:8],' | '.join(lits))
