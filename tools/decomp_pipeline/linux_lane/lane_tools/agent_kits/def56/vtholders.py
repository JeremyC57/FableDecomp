# vtholders.py <obj> <vtsym>...: the functions in <obj> whose relocations reach each listed ??_7 symbol
import sys,re,subprocess
o=sys.argv[1]; out=subprocess.run(['llvm-objdump','-d','-r','--no-show-raw-insn',o],capture_output=True,text=True).stdout.splitlines()
cur=None; hold={}
for l in out:
    m=re.match(r'^[0-9a-f]+ <(.*)>:$',l)
    if m: cur=m.group(1); continue
    if cur and 'IMAGE_REL_I386' in l:
        t=l.split()[-1]
        if t in sys.argv[2:]: hold.setdefault(t,set()).add(cur)
for t in sys.argv[2:]: print(t, "<-", sorted(hold.get(t,[])))
