from lib import *
import re
T=[s for s in sec if s[0]=='.text'][0];tx=d[T[2]:T[2]+T[3]]
U=re.compile(rb'\x56\x8b\xf1\x8a\x46\x0d\x84\xc0\x74\x14\x8b\x56\x04\x8b\x0e\x33\xc0\x8a\x46\x0c\x50\xe8(....)\xc6\x46\x0d\x00\x5e\xc3',re.S)
Q=re.compile(rb'\x56\x8b\xf1\x8b\x56\x04\x8b\x0e\x33\xc0\x8a\x46\x0c\x50\xe8(....)\xc6\x46\x0d\x00\x5e\xc3',re.S)
R=collections.defaultdict(dict);rowset={r['address'] for r in rows}
for k,p in(('U',U),('S',Q)):
    for m in p.finditer(tx):
        e=T[1]+m.start(1)+4;t=(e+struct.unpack('<i',m[1])[0])&0xffffffff
        R[t].setdefault(k,[]).append(T[1]+m.start())
for t in sorted(R):
    print('%08x'%t,{k:['%08x%s %s'%(a,'*' if '%08x'%a in rowset else '',SELF.get('%08x'%a,'')[:110]+' MAP '+M.get('%08x'%a,{}).get('name','')[:60]) for a in v] for k,v in R[t].items()})
