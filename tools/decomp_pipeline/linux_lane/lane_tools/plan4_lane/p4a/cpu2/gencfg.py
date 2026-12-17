import sys, glob, os, re
sys.path.insert(0,'tools/decomp_pipeline'); import verify_and_land as V
M='/tmp/claude-0/s/998039617953/scratchpad/p4a/cpu2'
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if l.count('\t')>=2}
E={}
for l in open(M+'/edits.tsv'):
    a,o,n=l.rstrip('\n').split('\t'); E.setdefault(a,[]).append((o,n))
own=[]; leq=[]; hah=[]
for f in sorted(glob.glob(M+'/new/*.cpp')):
    b=os.path.basename(f); a=b[-12:-4]; rel='00/%s/%s'%(a[2:4],b); h='rebuild/src/compiled/'+rel
    ht=open(h).read(); nt=open(f).read(); nl=re.search(r'^// Leaf: *(\S+)',nt,re.M).group(1)
    ol=SS.get(a) or ''
    if not ol:
        m=re.search(r'^// Leaf: *(\S+)',ht,re.M); ol=m.group(1) if m else ''
    assert nl.endswith('Z'), (a,nl); assert ol.endswith('Z'), (a,'OLD',ol)
    own.append((a,rel,ol,nl))
    maps=[(o,n) for o,n in E.get(a,[]) if o!=ol]
    if maps:
        for o,n in maps: leq.append((a,ol,nl,o,n))
    else: leq.append((a,ol,nl))
    hh=V.shared_header_redefinitions(ht); nh=V.shared_header_redefinitions(nt)
    if nh:
        assert set(nh)<=set(hh), (a,'HDR CHANGED',hh,nh)
        hah.append(a)
W=lambda fn,rs: open(M+'/cfg/'+fn,'w').write(''.join('\t'.join(r)+'\n' for r in rs))
W('owners.tsv',own); W('leafeq.tsv',leq); open(M+'/cfg/hdr_as_head.txt','w').write(''.join(x+'\n' for x in hah))
open(M+'/cfg/rows.txt','w').write(''.join(r[0]+'\n' for r in own))
print(len(own),'owners;',len(leq),'leafeq lines;',len(hah),'hdr_as_head')
for r in own:
    if r[2]!=r[3]: print('SELF', r[0], r[2][:70], '->', r[3][:100])
