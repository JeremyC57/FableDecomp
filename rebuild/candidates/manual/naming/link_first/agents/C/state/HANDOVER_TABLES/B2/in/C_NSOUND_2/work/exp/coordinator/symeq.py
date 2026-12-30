# usage: symeq.py SYMBOL obj... -- disassembly + relocations of SYMBOL per object (addresses stripped), sha1; RN564-2's identity test
import sys,subprocess,re,hashlib
sym=sys.argv[1]
for o in sys.argv[2:]:
    out=subprocess.run(['llvm-objdump','-d','-r','--no-show-raw-insn','--disassemble-symbols='+sym,o],capture_output=True,text=True).stdout
    body=[l for l in out.splitlines()[out.splitlines().index(next((x for x in out.splitlines() if x.rstrip().endswith(sym+'>:')),''))+1:] if l.strip()] if sym+'>:' in out else []
    norm=[re.sub(r'^\s*[0-9a-f]+:\s*','',l).strip() for l in body]
    norm=[re.sub(r'0x[0-9a-f]+ <[^>]*>','<L>',l) for l in norm]
    raw=subprocess.run(['llvm-objdump','-d','--disassemble-symbols='+sym,o],capture_output=True,text=True).stdout
    n=len([l for l in raw.splitlines() if re.match(r'^\s+[0-9a-f]+:',l)])
    print(f"{hashlib.sha1(chr(10).join(norm).encode()).hexdigest()[:12] if norm else 'nosym':12} insns={n} {o.split('/')[-1]}")
