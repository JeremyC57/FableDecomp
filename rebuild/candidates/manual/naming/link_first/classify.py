import sys,glob,collections,csv
S=sys.argv[1]; LP=S+'/link_probe2'; N=sys.argv[2]
def rows(pat):
    for f in sorted(glob.glob(LP+'/'+pat)):
        it=open(f).read().split('\n'); h=it[0].split('\t')
        for l in it[1:]:
            if l: yield dict(zip(h,l.split('\t')))
def addrs(s): return [a.strip().lower() for a in s.replace(';',',').split(',') if a.strip()]
names={}; 
for l in open(N).read().split('\n')[1:]:
    if not l: continue
    f=l.split('\t'); names[f[0].lower()]=f
DONE={'agree_pdb','agree_std','agree_proc'}
tags=collections.defaultdict(set)
# 1 collisions: one spelling, several addresses (probe duplicates diff_addr)
for r in rows('coffonly/duplicates.tsv'):
    if r['addr_relation']=='diff_addr':
        k='C_strong' if r['kind']=='strong' else 'C_pickany_differ' if r['kind']=='pickany_differ' else 'C_pickany_same'
        for a in addrs(r['self_addrs']): tags[a].add(k)
# same at head: NAMES symbol shared by several addresses
by=collections.defaultdict(list)
for a,f in names.items():
    if f[1]: by[f[1]].append(a)
for s,al in by.items():
    if len(al)>1:
        for a in al: tags[a].add('C_shared_spelling_head')
# 2 wrong bindings
for r in rows('coffonly/wrong_bindings.tsv'):
    k=r['kind']
    if k.startswith('wrong_'):
        tags[r['retail_target'].lower()].add('W_'+k[6:])
# 3 unresolved splits
aliased=set(r['from'] for r in rows('coffonly/alias_table.tsv'))
after=set(r['symbol'] for r in rows('coffonly/unresolved.tsv') if r['symbol'] not in aliased)
for r in rows('coffonly/unresolved.tsv'):
    if r['class'].startswith('a_split'):
        k='U_split_alias_fixes' if r['symbol'] not in after else 'U_split_no_alias'
        for a in addrs(r['targets']): tags[a].add(k)
# vftable alias resolved slots (placeholder names fixed by alias)
for r in rows('vft_alias.tsv'):
    if r['result']=='alias': tags[r['retail_target'].lower()].add('U_vslot_alias_fixes')
def group(t):
    if t & {'C_strong','C_pickany_differ','W_other_row_self'}: return '1_collision'
    if any(x.startswith('W_') for x in t): return '2_wrong_binding'
    if 'U_split_no_alias' in t: return '3_unresolved_no_alias'
    if t & {'U_split_alias_fixes','U_vslot_alias_fixes'}: return '4_unresolved_alias_fixes'
    if 'C_pickany_same' in t: return '5_identical_copies'
    return '6_cosmetic'
out=open(sys.argv[3] if len(sys.argv)>3 else 'BY_ADDRESS.tsv','w'); out.write('address\tstatus\ttier\tgroup\ttags\tsymbol\n')
cnt=collections.Counter(); cnt_done=collections.Counter(); st=collections.Counter()
for a,f in sorted(names.items()):
    g=group(tags.get(a,set()))
    if f[3] in DONE: cnt_done[g]+=1
    else: cnt[g]+=1; st[(g,f[3])]+=1
    out.write('\t'.join([a,f[3],f[4],g,','.join(sorted(tags.get(a,()))),f[1]])+'\n')
print('OPEN', sorted(cnt.items()), sum(cnt.values()))
print('DONE', sorted(cnt_done.items()), sum(cnt_done.values()))
for k,v in sorted(st.items()): print(k,v)
print('tag addrs not in NAMES', len(set(tags)-set(names)))
