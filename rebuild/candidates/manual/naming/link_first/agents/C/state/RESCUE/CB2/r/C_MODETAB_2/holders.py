# every landed row of Fable.exe whose bytes hold the address of one of the kit's tables, and is not in the kit
import re,struct,bisect,os,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; M=L+'r/C_MODETAB_2/'; d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
vs,va,rs,ro=sec[0]; T=d[ro:ro+rs]; base=0x400000+va
rows=sorted(int(f.strip()[-12:-4],16) for f in open(L+'r/files.txt') if re.search(r'_[0-9a-f]{8}\.cpp$',f.strip()))
kit=set(open(M+'in.txt').read().split()); K={l.split('\t')[5]:l.split('\t') for l in open(M+'tables.tsv')}; out={}
for t in K:
    b=struct.pack('<I',int(t,16)); i=T.find(b)
    while i>=0:
        a=base+i; r=rows[bisect.bisect_right(rows,a)-1]; out.setdefault('%08x'%r,set()).add((t,a-r)); i=T.find(b,i+1)
for r in sorted(out):
    if r not in kit: print(r,sorted(out[r]))
