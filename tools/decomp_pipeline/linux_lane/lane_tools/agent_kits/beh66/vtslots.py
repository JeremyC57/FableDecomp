# vtslots.py <obj> <class-mangled-part e.g. CModeDrained@NCreatureMode> <retail_vtable_va>: the object's ??_7 slot symbols (relocation order) mapped to
# landed-leaf addresses, against the retail vtable dwords. Prints per slot: idx, retail target, object symbol, the landed address of that symbol, OK/DIFF.
import sys,os,re,subprocess,struct
o,cls,va=sys.argv[1],sys.argv[2],int(sys.argv[3],16)
W=os.environ['W']; exe=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',exe,0x3c)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; op=struct.unpack_from('<H',exe,pe+20)[0]
secs=[struct.unpack_from('<IIII',exe,pe+24+op+40*i+8) for i in range(ns)]
def rd(a):
    for vs,v,rs,ro in secs:
        if v<=a-0x400000<v+rs: return struct.unpack_from('<I',exe,a-0x400000-v+ro)[0]
leaf={}
out=subprocess.run(['grep','-rH','^// Leaf: ',W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout
for l in out.splitlines():
    m=re.search(r'_([0-9a-f]{8})\.cpp:// Leaf: (\S+)',l)
    if m: leaf.setdefault(m.group(2),[]).append(m.group(1))
sym=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout
vt=f'??_7{cls}@@6B@'
m=re.search(r'Name: '+re.escape(vt)+r'\n.*?\n\s*Section: \S+ \((\d+)\)',sym,re.S)
if not m: print('NO_VFTABLE',vt); sys.exit(1)
sec=int(m.group(1))
rel=subprocess.run(['llvm-readobj','-r',o],capture_output=True,text=True).stdout
blk=re.search(r'Section \('+str(sec)+r'\) \S+ \{\n(.*?)\n\s*\}',rel,re.S)
rels=[]
for l in (blk.group(1).splitlines() if blk else []):
    p=l.split()
    if len(p)>=3: rels.append((int(p[0],16),p[2]))
rels.sort(); bad=0
for off,s in rels:
    i=off//4; t=rd(va+off); got=leaf.get(s,['?'])
    ok=('%08x'%t) in got
    bad+=not ok
    print(i,'%08x'%t,s,','.join(got),'OK' if ok else 'DIFF')
print('VTSLOTS',vt,'OK' if not bad else f'{bad} DIFF')
