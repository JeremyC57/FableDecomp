# callsites.py <exe> <W> <hex target>: retail E8 call sites of target -> containing catalog functions and their landed files
import sys,struct,bisect,glob,os
E=open(sys.argv[1],'rb').read(); W=sys.argv[2]; tgt=int(sys.argv[3],16)
pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
for i in range(ns):
    n,vs,va,rs,ro=struct.unpack_from('<8sIIII',E,so+40*i)
    if n.startswith(b'.text'): break
base=0x400000+va; sites=[]
for off in range(ro, ro+rs-5):
    if E[off] in (0xE8,0xE9) and (base+(off-ro))+5+struct.unpack_from('<i',E,off+1)[0]==tgt: sites.append(base+(off-ro))
cat={}
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv'):
    q=l.split('\t')
    if len(q)>2 and q[0][:8].isalnum() and q[0]!='address':
        try: cat[int(q[0],16)]=int(q[2])
        except ValueError: pass
starts=sorted(cat)
fs={}
for s in sites:
    i=bisect.bisect_right(starts,s)-1; st=starts[i]; k='%08x'%st if s<st+cat[st] else 'GAP_after_%08x'%st
    fs.setdefault(k,[]).append('%08x%s'%(s,'j' if E[ro+s-base]==0xE9 else ''))
print('#',len(sites),'sites',len(fs),'functions')
for f in sorted(fs):
    g=glob.glob(W+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(f[:2],f[2:4],f))
    print(f, len(fs[f]), ','.join(fs[f]), g[0].split('/compiled/')[1] if g else 'NOTLANDED')
