import re,sys,collections
sys.path.insert(0,'tools/decomp_pipeline'); import naming_status as NS
sets={}
for fn,lab in (("egor_pdb_names.tsv","egor"),("fablewin_pdb_names.tsv","fablewin")):
    s=set()
    for r in NS.read_tsv(NS.P("ghidra_out",fn)):
        if len(r)>1: s.add(r[1])
    sets[lab]=s
sets['egod']=set(NS.egod_names())
pat=re.compile(r'^\?(_M_lower_bound|_M_upper_bound)@\?\$(_Rb_tree|_Tree)@')
for lab,s in sets.items():
    c=collections.Counter(); ex={}
    hits=[x for x in s if '_M_lower_bound' in x or '_M_upper_bound' in x or 'lower_bound' in x or 'upper_bound' in x]
    for x in hits:
        m=re.match(r'^\?(\w+)@\?\$(\w+)@',x)
        mem,cls=(m.group(1),m.group(2)) if m else ('?','?')
        # return form after the access/const letters: find '@@' + [A-Z][A-E]
        if '_Rb_tree_node_base@' in x.split('@@Q')[ -1] or re.search(r'@@[A-Z]BEPAU_Rb_tree_node_base@',x): rf='node_base'
        elif re.search(r'@@[A-Z][A-E]EPAU\?\$_Rb_tree_node@',x): rf='node_ptr'
        else: rf='other'
        acc=re.search(r'@@([A-Z])([A-E])E',x); a=acc.group(0)[2:4] if acc else '?'
        k=(mem,cls,rf,a); c[k]+=1; ex.setdefault(k,x)
    print('==',lab,len(s),'names;',len(hits),'bound hits')
    for k,v in sorted(c.items()): print(' ',v,k,ex[k][:220])
