import os,sys,struct,glob,re
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(ns):
    o=pe+24+oh+40*i; nm=d[o:o+8]; vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); secs.append((nm,va+0x400000,rs,rp))
t=[s for s in secs if s[0].startswith(b'.text')][0]
tb=t[1]; txt=d[t[3]:t[3]+t[2]]
pro=bytes.fromhex('568bf18b460485c07427')
for a in sys.argv[1:]:
    c=int(a,16); hits=[]
    for m in re.finditer(b'\xe8',txt):
        i=m.start()
        if i+5>len(txt): break
        r=struct.unpack_from('<i',txt,i+1)[0]
        if tb+i+5+r==c: hits.append(tb+i)
    out=[]
    for h in hits:
        s=h-0x12-tb
        ref=txt[0x52dfd0-tb:0x52dfd0-tb+51]
        b=txt[s:s+51]
        tag='CLEAR' if b[:0x13]==ref[:0x13] and b[0x17:]==ref[0x17:] else ''
        out.append('%08x%s'%(h,('('+tag+'@%08x)'%(h-0x12)) if tag else ''))
    print(a,len(hits),' '.join(out))
