"""which of the equal tree destructors is ~_Rb_tree and which ~map: measured on every landed pair whose names are settled"""
from spell import *
T=collections.defaultdict(dict)
for a,n in selfn.items():
    m=re.match(r'\?\?1\?\$(_Rb_tree|map|set|multimap|multiset)@',n)
    if m and a in rows:
        c=calls(a)
        if c and c[0] in selfn: T[c[0]].setdefault(m.group(1),[]).append(a)
if __name__=='__main__':
    lo=hi=0; ex=[]
    for e,d in T.items():
        if '_Rb_tree' in d and len(d)>1:
            for k,v in d.items():
                if k=='_Rb_tree': continue
                for x in v:
                    for y in d['_Rb_tree']:
                        if y<x: lo+=1
                        else: hi+=1; ex.append((y,x,k))
    print('tree below map/set:',lo,'above:',hi,ex)
    print('trees landed',sum(len(d.get('_Rb_tree',[])) for d in T.values()),'maps',sum(len(v) for d in T.values() for k,v in d.items() if k!='_Rb_tree'))
