"""noalloc.py KIT...: every symbol of the rows' new objects (q/ROW.n.obj; own name and called names) that has an STL container without an allocator argument"""
import re,os,subprocess,sys,collections
L=os.environ.get('L','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4')
pat=re.compile(r'\?\$(vector|list|deque|set|map|multimap|_Rb_tree|_Vector_base|_List_base)@')
def bad(s):
    r=[]
    for m in pat.finditer(s):
        if 'allocator' not in s[m.end():]: r.append(m[1])
    return r
for K in sys.argv[1:]:
    T=collections.defaultdict(set)
    for a in open(f'{L}/in/{K}/rows.txt').read().split():
        o=f'{L}/q/{a}.n.obj'
        if not os.path.exists(o): print(K,a,'no object'); continue
        t=subprocess.run(['objdump','-r',o],capture_output=True,text=True).stdout
        for l in t.splitlines():
            m=re.match(r'[0-9a-f]{8} (DISP32|dir32|rva32)\s+(\S+)',l)
            if m and bad(m[2]): T[m[2]].add((a,'call' if m[1]=='DISP32' else 'data' if m[1]=='dir32' else 'def'))
    for s,v in sorted(T.items()):
        k={x for _,x in v}
        print(K,'/'.join(sorted(k)),' '.join(sorted({a for a,_ in v})),s[:170])
