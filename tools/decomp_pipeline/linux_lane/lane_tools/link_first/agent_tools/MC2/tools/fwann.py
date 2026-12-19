import os,sys,struct,re
X='/tmp/claude-0/s/998039617953/scratchpad/dl/debug_owner/FableWin.exe'
d=open(X,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];ns=struct.unpack_from('<H',d,pe+6)[0];oh=struct.unpack_from('<H',d,pe+20)[0]
ib=struct.unpack_from('<I',d,pe+24+28)[0]
secs=[struct.unpack_from('<8sIIII',d,pe+24+oh+i*40) for i in range(ns)]
def rs(va):
    r=va-ib
    for nm,vs,rva,rsz,rp in secs:
        if rva<=r<rva+vs:
            o=rp+r-rva; e=d.find(b'\0',o,o+120); s=d[o:e]
            if e>o and all(32<=c<127 for c in s): return s.decode()
W=os.environ['W']; slots={}; tslots={}
for l in open(f'{W}/ghidra_out/cgsi_slots_aligned.tsv'):
    if l.startswith('#'): continue
    p=l.split('\t'); slots[int(p[0])*4]=p[2].replace('CGameScriptInterface::','G.')
lastoff={}
for l in open(sys.argv[1]):
    l=l.rstrip('\n'); ann=''
    m=re.search(r'mov (e\wx), dword ptr \[e\wx \+ 0x([0-9a-f]+)\]$',l)
    if m: lastoff[m.group(1)]=int(m.group(2),16)
    m=re.search(r'call (e\wx)$',l)
    if m and m.group(1) in lastoff: ann='   ; slot+'+hex(lastoff[m.group(1)])+' '+slots.get(lastoff[m.group(1)],'?')
    m=re.search(r'push 0x([0-9a-f]{6,7})$',l)
    if m:
        s=rs(int(m.group(1),16))
        if s: ann='   ; "'+s+'"'
    print(l+ann)
