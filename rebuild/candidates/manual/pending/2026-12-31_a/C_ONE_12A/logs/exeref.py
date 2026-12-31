"""exeref.py KIT OUT : every place in Fable.exe that refers to an address of plan KIT (rel32 of e8/e9/0f8x, or the address as a dword anywhere in .text) with the landed row it stands in (greatest row address not above it). Reads only."""
import sys,os,re,csv,struct,bisect
S=os.environ['S'];K,OUT=sys.argv[1:3]; T=set()
for r in csv.reader(open(S+'/keep/ED6/TABLE.tsv'),delimiter='\t',quoting=3):
    if len(r)>9 and (r[2]==K or K=='ALL'): T.add(int(r[0],16))
SZ={0x013893ac:0x30,0x013bda70:0x400,0x013cb530:0x1000}  # data reached inside: UnitSet (four C3DVector), glyphLookup, GFastArcCosTable (upper bounds)
IN={a+4*k:a for a,n in SZ.items() if a in T for k in range(n//4)}; IN.update({a:a for a in T}); T=set(IN)
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
rows=sorted(int(x[-12:-4],16) for d,_,f in os.walk(S+'/lanes/ED2/snap/rebuild/src/compiled') for x in f if x.endswith('.cpp')); H=[]
own=lambda a: rows[bisect.bisect_right(rows,a)-1]
for i in range(ns):
    vs,rva,rs,rp,ch=struct.unpack_from('<IIII12xI',E,so+40*i+8)
    if not ch&0x20000000: continue
    b=E[rp:rp+rs]; va=0x400000+rva
    for m in re.finditer(rb'(?=[\xe8\xe9]|\x0f[\x80-\x8f])',b):
        o=m.start(); k=o+(1 if b[o]!=0x0f else 2)
        if k+4<=len(b):
            t=(va+k+4+struct.unpack_from('<i',b,k)[0])&0xffffffff
            if t in T: H.append((own(va+o),va+o,IN[t],'rel'))
    for t in T:
        p=struct.pack('<I',t); o=b.find(p)
        while o>=0: H.append((own(va+o),va+o,IN[t],'abs')); o=b.find(p,o+1)
open(OUT,'w').write(''.join('%08x\t%08x\t%08x\t%s\n'%h for h in sorted(H))); print(len(H),'references in',len({h[0] for h in H}),'rows')
