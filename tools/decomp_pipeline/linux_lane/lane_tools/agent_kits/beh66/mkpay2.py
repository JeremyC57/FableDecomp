# mkpay2.py <batch>: payload.json from rows.tsv + src/<a>.cpp + src/<a>_test.cpp
import json,sys,re
B=sys.argv[1]; out=[]
for l in open(B+'/rows.tsv').read().splitlines()[1:]:
    a,m,n,ln=l.split('\t'); s=open(f'{B}/src/{a}.cpp').read(); t=open(f'{B}/src/{a}_test.cpp').read()
    out.append(dict(address=a,module=m,name=n,source_cpp=s,test_cpp=t,pass_pattern=f'{a}_TEST PASS',leaf=re.search(r'// Leaf: (\S+)',s).group(1)))
json.dump({'result':{'authored':out}},open(B+'/payload.json','w'),indent=1)
