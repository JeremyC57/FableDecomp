"""defs.py OBJ: external .text definitions with COMDAT kind and size, one per line"""
import sys,subprocess,re
t=subprocess.run(['llvm-readobj','--sections','--symbols',sys.argv[1]],capture_output=True,text=True).stdout
size={m[1]:int(m[2]) for m in re.finditer(r'Section \{\s+Number: (\d+)\s+Name: \.text.*?RawDataSize: (\d+)',t,re.S)}
B=re.split(r'\n  Symbol \{',t); sel={}
for b in B:
    m=re.search(r'Section: \S+ \((\d+)\)',b); q=re.search(r'Selection: (\S+)',b)
    if m and q: sel[m[1]]=q[1]
for b in B[1:]:
    n=re.search(r'Name: (.*)',b); m=re.search(r'Section: (\S+) \((\d+)\)',b)
    if n and m and m[1].startswith('.text') and not n[1].startswith('.text'):
        k={'NoDuplicates':'STRONG','Any':'pickany',None:'STRONG(plain)'}.get(sel.get(m[2]),sel.get(m[2])); st='static ' if 'StorageClass: Static' in b else ''
        print(f'{k:8} {size.get(m[2],0):5} {st}{n[1]}')
