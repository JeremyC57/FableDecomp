"""slots.py TABLE [N]: retail class table entries with their landed selves, and its RTTI type (scratch)"""
import sys,struct
sys.path.insert(0,'/opt/fable_lane/p9_b6/wt2/tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all
S={l.split('\t')[0]:l.split('\t')[1] for l in open('/opt/fable_lane/p9_b6/wt2/rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
t=int(sys.argv[1],16); n=int(sys.argv[2]) if len(sys.argv)>2 else 12
d=lambda a:struct.unpack('<I',bytes(pk_all.rd(a,4)))[0]
try:
    c=d(t-4); td=d(c+12); s=bytes(pk_all.rd(td+8,80)).split(b'\0')[0].decode(); h=d(c+16); nb=d(h+8); arr=d(h+12)
    b=[bytes(pk_all.rd(d(d(arr+4*i))+8,80)).split(b'\0')[0].decode() for i in range(nb)]; print('RTTI',s,'bases',b)
except Exception as e: print('no RTTI',e)
for i in range(n):
    v=d(t+4*i)
    if not 0x401000<=v<0x1229000: break
    print(i,'%08x'%v,S.get('%08x'%v,'-')[:150])
