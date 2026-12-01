#!/usr/bin/env python3
# mk.py <addr> : builds work/pay/<addr>/{payload.json,oracle.tsv} from P1/rows + P1/tests (oracle stays in work/)
import sys, os, re, json, struct, csv
P='/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfm2/P1'
R='/home/user/FableDecomp'
LEN={'00700ae0':1322,'0076cce0':754,'00881c90':874,'0096a3c0':872,'0097a1b0':1143,'0098e7d0':840,'009f3da0':582,'00a1b5a0':1136,'00a4cec0':1128,'00a4d330':1083}
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]
def rd(va,ln):
    rva=va-0x400000
    for i in range(n):
        nm,vs,vaddr,rs,ro=struct.unpack_from('<8sIIII',d,pe+24+oh+40*i)
        if vaddr<=rva<vaddr+vs: return d[ro+rva-vaddr:ro+rva-vaddr+ln]
    raise SystemExit('bad')
names={}
for r in csv.reader(open(R+'/rebuild/candidates/manual/UNMATCHED_ROWS.tsv',encoding='utf-8',errors='replace'),delimiter='\t'):
    if r and r[0].lower() in LEN: names[r[0].lower()]=(r[1],r[2])
BASE=['/O2','/Oy','/W3']
for a in sys.argv[1:]:
    src=open(f'{P}/rows/{a}.cpp',encoding='utf-8',errors='surrogateescape').read()
    tst=open(f'{P}/tests/{a}_test.cpp',encoding='utf-8',errors='surrogateescape').read()
    lf=re.search(r'^//\s*Leaf:\s*(\S+)',src,re.M).group(1)
    m=re.search(r'^//\s*Flags:(.*)$',src,re.M)
    fl=[t for t in (m.group(1).split() if m else []) if t.startswith('/') and t not in BASE]
    mod,nm=names[a]
    e=dict(address=a,module=mod,name=nm,source_cpp=src,test_cpp=tst,pass_pattern=f'{a}_TEST PASS',leaf=lf)
    if fl: e['flags']=fl
    D=f'{P}/work/pay/{a}'; os.makedirs(D,exist_ok=True)
    json.dump({'result':{'authored':[e]}},open(D+'/payload.json','w'))
    open(D+'/oracle.tsv','w').write('address\tname\tlength\tbytes\n'+f'{a}\t{mod}::{nm}\t{LEN[a]}\t{rd(int(a,16),LEN[a]).hex()}\n')
    print(a,mod,nm,LEN[a],fl,lf[:60])
