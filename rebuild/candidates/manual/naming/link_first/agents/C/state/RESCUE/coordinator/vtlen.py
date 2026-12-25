# vtlen.py DIR_OF_VT_FILES: for every table line of vtgate2 (*.vt: "obj ??_7X retail ADDR slots N") the length in Fable.exe: count from the table to the first word that is no address in .text or to the next table start (reloc_bindings ??_7, rtti-vtables, a word that code names); prints the ones that differ
import sys,os,re,struct,glob
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',b,o+40*i) for i in range(n)]; IB=0x400000
def rd4(va):
    r=va-IB
    for nm,vs,v,rs,p in sec:
        if v<=r<v+rs: return struct.unpack_from('<I',b,p+r-v)[0]
nm,vs,v,rs,p=[s for s in sec if s[0].startswith(b'.text')][0]; T0,T1=IB+v,IB+v+vs; text=b[p:p+rs]
starts=set()
W=os.environ['W']
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.split('\t')
    if q[0].startswith('??_7') and re.match('^[0-9a-f]{8}$',q[1].strip()): starts.add(int(q[1],16))
FS={int(l.split('\t')[0],16) for l in open(W+'/rebuild/manifest/functions.tsv',errors='replace') if re.match('^[0-9a-fA-F]{8}\t',l)}   # function starts
want={}
for f in glob.glob(sys.argv[1]+'/*.vt'):
    for m in re.finditer(r'(\?\?_7\S+) retail ([0-9a-f]{8}) slots (\d+)',open(f).read()): want.setdefault((m.group(1),int(m.group(2),16),int(m.group(3))),set()).add(os.path.basename(f)[:8])
bad=0; ok=0
for (s,a,k),rs_ in sorted(want.items(),key=lambda x:x[0][1]):
    c=0; why=''
    while 1:
        x=a+4*c
        if c and x in starts: why='next table (bindings)'; break
        w=rd4(x)
        if w is None or not T0<=w<T1: why='no code address'; break
        if c>=k and text.find(struct.pack('<I',x))>=0: why='code names the next word'; break   # only behind our own end: a match of four bytes inside our slots is chance, the names there are checked
        c+=1
    while c>1 and rd4(a+4*(c-1)) not in FS: c-=1; why='the word behind is no function start'
    if c!=k: bad+=1; print('DIFF',s,'%08x'%a,'ours',k,'Fable.exe',c,why,','.join(sorted(rs_)))
    else: ok+=1
print(ok,'tables with the length of Fable.exe,',bad,'differ')
