"""mknames.py KIT LV : research/rd_KIT/names_here.tsv for exekit.sh (after a first run of it): (1) every ?A0x name that an object of the kit refers to and that, without the number, the kit (TABLE_CHANGES add lines, SELF_SYMBOLS)
or HEAD (reloc_bindings, self_symbols) binds to ONE address; (2) own names of rows whose Leaf line is no C++ name (extern "C"), which exe.py does not read: from OWNERS.tsv, equal to the Leaf line. Nothing else; prints what it cannot bind."""
import re,sys,os,glob,collections
S='SCRATCH/'; K,V=sys.argv[1:3]; KD=S+'codex_review/kits/'+K+'/'; R='/home/user/FableDecomp/rebuild/'; sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import objeq_rename as OQ
n=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); T=collections.defaultdict(set); rd=lambda p:[l.rstrip('\n').split('\t') for l in open(p,encoding='latin1')] if os.path.exists(p) else []
for q in rd(R+'oracles/reloc_bindings.tsv'): '?A0x' in q[0] and T[n(q[0])].add(q[1])
for p in (R+'oracles/self_symbols.tsv',KD+'SELF_SYMBOLS.tsv'):
    for q in rd(p): len(q)>1 and '?A0x' in q[1] and T[n(q[1])].add(q[0])
for q in rd(KD+'TABLE_CHANGES.tsv'): q[0]=='add' and '?A0x' in q[1] and T[n(q[1])].add(q[2])
bad=set(re.findall(r'(\?\S*\?A0x[0-9a-f]{8}\S*)',open(S+'research/rd_%s/exe.out'%K,encoding='latin1').read())); O=set()
for a in open(KD+'rows.txt').read().split():
    p='%s/%s/%s/%s/%s.obj'%(V,a[:2],a[2:4],a,a)
    if not os.path.exists(p): continue
    for y in OQ.coff(p)[1].values():
        s=y['name']
        if '?A0x' in s:
            t=T.get(n(s),set())
            if len(t)>1: t={q[3] for q in rd(KD+'logs/HAND.tsv') if len(q)>3 and q[0]==a and n(q[2])==n(s)} or t      # one name in two files: the row's own HAND line has the target read in Fable.exe
            if len(t)==1: O.add((a,s) if next(iter(t))==a else (s,next(iter(t))))      # 30 Dec 14:50: address TAB name only from the row's own object (exe.py keeps one per address), else name TAB address
            elif any(s.startswith(b) for b in bad): print('NOT BOUND',a,s[:120],t)
for q in rd(KD+'OWNERS.tsv')[1:]:
    if len(q)>1 and not q[1].startswith('?') and not q[1].startswith('_$E'):
        f=(glob.glob(KD+'stage/rebuild/src/compiled/*/*/*_%s.cpp'%q[0])+glob.glob(R+'src/compiled/*/*/*_%s.cpp'%q[0]))[0]; m=re.search(r'(?m)^// Leaf: *(\S+)',open(f,encoding='latin1').read())
        if m and m[1]==q[1]: O.add((q[0],q[1]))
open(S+'research/rd_%s/names_here.tsv'%K,'w').write(''.join('%s\t%s\n'%x for x in sorted(O))); print('names_here lines',len(O))
# C, 30 Dec: the same names with the number left open (?A0x*), full length, for logs/names_open.tsv: name TAB address
op={(re.sub(r'\?A0x[0-9a-f]{8}','?A0x*',(x[0] if x[0].startswith('?') else x[1])),(x[1] if x[0].startswith('?') else x[0])) for x in O if '?A0x' in x[0]+x[1]}
open(S+'research/rd_%s/names_open.tsv'%K,'w').write(''.join('%s\t%s\n'%x for x in sorted(op))); print('names_open lines',len(op))
