# mkpay.py <head payload.json> <out.json> <srcdir> [addr=leaf ...]: the HEAD payload with each row's source_cpp (and test_cpp when
# <srcdir>/<a>_test.cpp exists) replaced from <srcdir>/<a>.cpp; rows without a source in srcdir are dropped; optional leaf overrides.
import json,sys,os
h,o,d=sys.argv[1:4]; lv=dict(x.split('=',1) for x in sys.argv[4:])
p=json.load(open(h)); out=[]
for e in p['result']['authored']:
    a=e['address']
    if not os.path.exists(f'{d}/{a}.cpp'): continue
    e['source_cpp']=open(f'{d}/{a}.cpp').read()
    if os.path.exists(f'{d}/{a}_test.cpp'): e['test_cpp']=open(f'{d}/{a}_test.cpp').read()
    if a in lv: e['leaf']=lv[a]
    out.append(e)
json.dump({'result':{'authored':out}},open(o,'w')); print(len(out),'rows')
