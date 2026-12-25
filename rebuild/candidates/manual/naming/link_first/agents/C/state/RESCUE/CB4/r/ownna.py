import re,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
C=['vector','list','deque','set','map','multimap','_Rb_tree','_Vector_base','_List_base']
def bad(s):
    r=[]
    for m in re.finditer(r'\?\$('+'|'.join(C)+')@',s):
        if 'allocator' not in s[m.end():]: r.append(m[1])
    return r
S={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t'); S.setdefault(c[0],c[1])
print('landed homes without allocator:',sum(1 for a,s in S.items() if bad(s)))
pdb=set()
for f in('egor','fablewin'): pdb|={l.rstrip('\n').split('\t')[1] for l in open(f'ghidra_out/{f}_pdb_names.tsv',errors='replace') if '\t' in l}
print('of them in a PDB as they stand:',sum(1 for a,s in S.items() if bad(s) and s in pdb))
for k in sorted(os.listdir(L+'in')):
    if not os.path.exists(L+f'in/{k}/rows.txt'): continue
    N={}
    if os.path.exists(L+f'in/{k}/names.txt'):
        for l in open(L+f'in/{k}/names.txt'):
            if '=' in l: a,s=l.strip().split('=',1); N[a]=s
    for a in open(L+f'in/{k}/rows.txt').read().split():
        s=N.get(a) or S.get(a,'')
        if bad(s): print(k,a,'NEW' if a in N else 'as HEAD',bad(s),s[:200])
