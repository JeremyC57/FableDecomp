# remu.py [--mut] COPY.obj HOME.obj HOME_ADDRESS NAMEPART [SELF_SYMBOLS.tsv] : RS4's emulator (SR28's wrapper hemu.py) on one copy against its home, whose object holds the kit's text
import sys,os
A=[x for x in sys.argv[1:] if x!='--mut']; MUT='--mut' in sys.argv; copy,home,ad,part=A[:4]
sys.argv=['x']; os.chdir('LANEROOT/sr/SR28/p2'); sys.path.insert(0,'LANEROOT/sr/SR28/p2')
import hemu as H
_n=H.names
def names():
    M=_n()
    for l in open(A[4]) if len(A)>4 else []:
        q=l.rstrip('\n').split('\t'); q=[x for x in q if x]
        s=[x for x in q if x.startswith('?')]; a=[x for x in q if H.re.fullmatch('(0x)?[0-9a-fA-F]{8}',x)]
        if s and a: M[s[0]]=int(a[0],16)
    return M
H.em.names=names
def homeof(h):
    for n,(c,r,ch) in H.funcs(home).items():
        if part in n and not H.diffat(c,r,int(h,16)): return n,len(c)
    return None,None
H.homeof=homeof
n,cl,hl,r=H.test(copy,ad,part); print(ad,'%s/%s'%(cl,hl),*r,(n or '')[:90],sep='\t')
if MUT: print('   deliberate mistakes reported: %d of %d'%H.control(copy,ad,part))
