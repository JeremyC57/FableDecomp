import re,os,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; X=S+'codex_review/kits/C_FILLINSERT_1/'; O=S+'wt_coord/rebuild/oracles/'
rd=lambda p:[l.rstrip('\n').split('\t') for l in open(p,encoding='latin-1')] if os.path.exists(p) else []
self={q[0]:q[1] for q in rd(O+'self_symbols.tsv') if len(q)>1}; b=[(q[0],q[1],q[2]) for q in rd(O+'reloc_bindings.tsv') if len(q)>2]
P=re.compile(r'^\?_M_fill_insert@.*@@IAEX')
print('HEAD self IAE',sorted(a for a,n in self.items() if P.match(n)),'bindings IAE',[(x[1],x[2]) for x in b if P.match(x[0])])
for q in rd(X+'SELF_SYMBOLS.tsv')[1:]: self[q[0]]=q[1]
B=set(b)
for q in rd(X+'TABLE_CHANGES.tsv')[1:]:
    if q[0]=='delete': B={x for x in B if not (x[0]==q[1] and x[1]==q[2])}
    elif q[0]=='add': B.add((q[1],q[2],q[3]))
    elif q[0]=='rewitness': B={x for x in B if not (x[0]==q[1] and x[1]==q[2])}|{(q[1],q[2],q[3])}
print('AFTER self IAE',sorted(a for a,n in self.items() if P.match(n)),'bindings IAE',sorted((x[1],x[2]) for x in B if P.match(x[0])))
print('AFTER self QAE',sum('?_M_fill_insert@' in n[:16] and 'QAEX' in n for n in self.values()),'bindings',sum(x[0].startswith('?_M_fill_insert@') and '@@QAEX' in x[0] for x in B))
for a in('00441020','00bcd660'): print(a,self.get(a),[x for x in B if x[1]==a])
print('old Pointee',[x for x in B if 'CUnprovenPointee_00b97cb0' in x[0]],[a for a,n in self.items() if 'CUnprovenPointee_00b97cb0' in n])
