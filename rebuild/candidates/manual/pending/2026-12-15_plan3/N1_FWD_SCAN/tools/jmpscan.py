# jmpscan.py OUT : every 16-byte-aligned 5-byte `E9 rel32` body in retail .text followed by int3 (CC) padding to the next 16 bytes;
# columns: addr target in_manifest self_of_addr self_of_target
import sys,struct
sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/adv'); import rdis
R='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_names5/rebuild/'
man={l.split('\t')[0] for l in open(R+'manifest/functions.tsv') if l[:1].isalnum()}
selfs={}
for l in open(R+'oracles/self_symbols.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1: selfs[p[0]]=p[1]
a0,vs,ro,rs=[s for s in rdis.secs if s[0]==0x401000][0]; tb=rdis.d[ro:ro+rs]
out=open(sys.argv[1],'w'); n=0
for i in range(0,len(tb)-16,16):
    if tb[i]!=0xE9: continue
    if tb[i+5:i+16]!=b'\xcc'*11: continue
    t=(a0+i+5+struct.unpack_from('<i',tb,i+1)[0])&0xffffffff; a='%08x'%(a0+i); tt='%08x'%t
    out.write('\t'.join([a,tt,'y' if a in man else 'n',selfs.get(a,'-'),selfs.get(tt,'-')])+'\n'); n+=1
print(n)
