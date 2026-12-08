# gname.py ann.txt: append Game-interface slot names (CGameScriptInterfaceBase.h `// N 0x...` comments) to indirect calls
import sys,re,os
W=os.environ['W']
names={}
for l in open(W+'/rebuild/include/engine/CGameScriptInterfaceBase.h'):
    m=re.search(r'virtual\s+(.*?)\s*(\w+)\((.*?)\)\s*(const)?\s*=\s*0;\s*//\s*(\d+)\s+0x',l)
    if m: names[int(m.group(5))]=m.group(2)+'('+m.group(3)+')'
for l in open(sys.argv[1]):
    l=l.rstrip('\n')
    m=re.search(r'call\s+DWORD PTR \[e\w\w\+0x([0-9a-f]+)\]',l)
    if m:
        s=int(m.group(1),16)//4
        l=re.sub(r'\s*;.*','',l)+'  ; G%d %s'%(s,names.get(s,'?')[:70])
    print(l)
