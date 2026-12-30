import sys,re,struct,capstone
sys.path.insert(0,'SCRATCH/rdnc3')
b=open('SCRATCH/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[struct.unpack_from('<IIII',b,so+40*i+8) for i in range(struct.unpack_from('<H',b,pe+6)[0])]
def off(a):
    a-=0x400000
    for vs,va,rs,ro in S:
        if va<=a<va+max(vs,rs): return a-va+ro
N={}
for f in('../tree/rebuild/oracles/self_symbols.tsv','../n2/names.tsv','names.tsv'):
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t'); N[q[0]]=q[1]
c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for r in sys.argv[1:]:
    t=open(f'src/{r}.cpp').read(); n=int(re.search(r'(\d+) bytes',t)[1]); a=int(r,16); print('==',r,n)
    for z in c.disasm(b[off(a):off(a)+n],a):
        if z.mnemonic=='call':
            k=z.op_str[2:].zfill(8) if z.op_str.startswith('0x') else z.op_str; print('  %x %s %s'%(z.address,k,N.get(k,'')[:90]))
