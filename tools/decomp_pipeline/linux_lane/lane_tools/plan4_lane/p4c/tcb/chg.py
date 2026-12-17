import sys, subprocess, re
# chg.py OLD.obj NEW.obj : list defined COMDAT function symbols whose comdat_cmp differs (or appear/disappear)
sys.path.insert(0,'/tmp/claude-0/s/998039617953/scratchpad/wt_p4c10/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import struct
def defs(path):
    d=open(path,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18; out=set(); i=0
    while i<nsym:
        o=symp+i*18; r=d[o:o+8]
        if r[:4]==b'\0\0\0\0':
            off=struct.unpack_from('<I',r,4)[0]; e=d.index(b'\0',strt+off); n=d[strt+off:e].decode('latin1')
        else: n=r.rstrip(b'\0').decode('latin1')
        val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8)
        if cls==2 and sec>0 and typ==0x20: out.add(n)
        i+=1+naux
    return out
a,b=sys.argv[1:3]; A=defs(a); B=defs(b)
for n in sorted(A-B): print('GONE', n)
for n in sorted(B-A): print('NEW', n)
C='/tmp/claude-0/s/998039617953/scratchpad/wt_p4c10/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
for n in sorted(A&B):
    r=subprocess.run(['python3',C,n,a,b],capture_output=True,text=True).stdout
    if not r.strip().endswith('IDENTICAL'):
        rl=[l for l in r.split('\n') if l.startswith('  reloc')]
        print('CHG', n, ' '.join(l.split('\t')[0] for l in r.split('\n') if 'DIFF' in l))
