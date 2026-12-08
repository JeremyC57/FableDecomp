# gname.py <batchdir>: per row, the vftable slot-0 (scalar deleting dtor) address, the landed row's // Leaf: there, and the PDB ??_G / ??_E names.
# Prints NAMEFIX lines (address, landed spelling, PDB spelling, sources) where the landed leaf is not ??_G<C>@@UAEPAXI@Z.
import sys,os,re,glob,struct,subprocess
A=os.environ['A']; W=os.environ['W']; B=sys.argv[1]
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
def rd(va,k):
    for i in range(ns):
        q=so+40*i; vsz,va_,rs,rp=struct.unpack_from('<IIII',E,q+8)
        if va_<=va-0x400000<va_+max(vsz,rs): return E[rp+va-0x400000-va_:rp+va-0x400000-va_+k]
for l in open(B+'/spec.tsv'):
    a,C,n,leaf,c5,vt=l.rstrip('\n').split('\t')[:6]
    g='%08x'%struct.unpack('<I',rd(int(vt,16),4))[0]
    lv=[]
    for f in glob.glob(f'{W}/rebuild/src/compiled/{g[0:2]}/{g[2:4]}/*_{g}.cpp'):
        m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); lv.append(m.group(1) if m else '?')
    if not lv or lv==['?']:
        lv=[x.split('\t')[1] for x in open(W+'/rebuild/oracles/self_symbols.tsv') if x.startswith(g+'\t')] or lv
    p=subprocess.run(['python3',A+'/tools/pdb.py',C,r'(\?\?_G|\?\?_E)'],capture_output=True,text=True,env=dict(os.environ)).stdout.split('\n')
    pn={x.split()[0]:' '.join(sorted({y.split(':')[0] for y in x.split()[1:]})) for x in p if x.strip()}
    want=f'??_G{C}@@UAEPAXI@Z'
    st='OK' if want in lv else 'NAMEFIX'
    print(f'{st}\t{g}\t{";".join(lv) or "-"}\t{want}\tPDB:{pn}')
