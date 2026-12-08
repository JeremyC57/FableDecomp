# build_batch.py <batchdir>: reads <batchdir>/spec.tsv (address class length leaf) and src/<address>.cpp, src/<address>_test.cpp;
# writes rows.tsv and payload.json.
import sys,os,json,re
d=sys.argv[1]; rows=[]; auth=[]
for l in open(d+'/spec.tsv'):
    if not l.strip() or l.startswith('#'): continue
    a,c,n,leaf=l.rstrip('\n').split('\t')[:4]
    a=a.lower().zfill(8)
    src=open(f'{d}/src/{a}.cpp').read(); tst=open(f'{d}/src/{a}_test.cpp').read()
    m=re.search(r'// Leaf: (\S+)',src); assert m and m.group(1)==leaf,(a,leaf)
    assert f'{a}_TEST PASS' in tst
    nm='Alloc'
    if '@' in c: c='::'.join(reversed(c.split('::')[0].split('@')))
    if not leaf.startswith('?Alloc@'): c,nm=c.rsplit('::',1)
    rows.append(f'{a}\t{c}\t{nm}\t{n}')
    auth.append(dict(address=a,module=c,name=nm,source_cpp=src,test_cpp=tst,pass_pattern=f'{a}_TEST PASS',leaf=leaf))
open(d+'/rows.tsv','w').write('address\tmodule\tname\tlength\n'+'\n'.join(rows)+'\n')
json.dump({'result':{'authored':auth}},open(d+'/payload.json','w'),indent=1)
print(len(auth),'rows')
