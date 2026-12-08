import sys, struct, re, subprocess
exe=sys.argv[1]; start=sys.argv[2]; ln=sys.argv[3]; wanted={int(x,16) for x in sys.argv[4:]}
d=open(exe,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
ib=struct.unpack_from('<I',d,pe+24+28)[0]
secs=[struct.unpack_from('<IIII',d,pe+24+so+40*i+8) for i in range(ns)]
def rd(va,n):
    rva=va-ib
    for vs,vaddr,rs,ro in secs:
        if vaddr<=rva<vaddr+rs: return d[ro+rva-vaddr:ro+rva-vaddr+n]
out=subprocess.run(['python3','-I','/opt/fable_lane/tools/fwdis.py',exe,start,ln],capture_output=True,text=True).stdout
for l in out.split('\n'):
    m=re.match(r'([0-9a-f]+) .*call 0x([0-9a-f]+)',l)
    if not m: continue
    t=int(m.group(2),16); b=rd(t,5)
    if b and b[0]==0xe9: t=t+5+struct.unpack('<i',b[1:5])[0]
    if t in wanted: print(m.group(1), hex(t))
