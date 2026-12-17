# acc21.py : make the wrong-access STLport member public (ruling 21a) in each owner row's local template model (run from the worktree root).
# For each LINES.tsv line (owner, X with access Q, P with access I): find the class body of the template in the owner source, wrap
# every in-class declaration of the member in `protected:` ... `public:` (only where the access there is public).
import re,sys,glob,csv
S='/tmp/claude-0/s/998039617953/scratchpad'; D=S+'/p4b/r21/d/'
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
import os; cat=CP.catalog(os.getcwd())
M=re.compile(r'^\?(\w+)@\?\$(\w+)@')
L=list(csv.DictReader(open(D+'out/_work/LINES.tsv'),delimiter='\t'))
done=set(); log=open(D+'acc21d.log','w')
for ln in L:
    o=ln['owner']; m=M.match(ln['X']); mem,tpl=m.group(1),m.group(2)
    if (o,mem,tpl) in done: continue
    done.add((o,mem,tpl))
    p='rebuild/src/compiled/'+cat[o]['Source']; t=open(p,encoding='utf-8',newline='').read().split('\n')
    # class body start
    cs=[i for i,l in enumerate(t) if re.search(r'\b(class|struct)\s+%s\b[^;]*$'%re.escape(tpl),l) and not l.strip().startswith('//')]
    cs=[i for i in cs if '{' in t[i] or (i+1<len(t) and t[i+1].strip().startswith('{'))]
    if len(cs)!=1: log.write('%s\t%s\tclass_starts=%d\n'%(o,tpl,len(cs))); continue
    i0=cs[0]; depth=0; started=False; end=None
    acc='public' if re.search(r'\bstruct\b',t[i0]) else 'private'
    ins=[]   # (line index, access at that point)
    for i in range(i0,len(t)):
        l=re.sub(r'//.*','',t[i])
        if started and depth==1:
            a=re.match(r'^\s*(public|protected|private)\s*:',l)
            if a: acc=a.group(1)
            if re.search(r'(^|[\s\*&])%s\s*\('%re.escape(mem),l) and not re.match(r'^\s*(return|if|else|\w+\s*=)',l) and re.match(r'^\s*(template\s*<[^>]*>\s*)?[\w:<>,\*& ]+\s[\*&]*%s\s*\('%re.escape(mem),l):
                # statement end: first line (from i) where depth returns to 1 after a ';' or a closed body
                d=0; j=i; body=False
                while True:
                    lj=re.sub(r'//.*','',t[j]); d+=lj.count('{')-lj.count('}')
                    if '{' in lj: body=True
                    if (body and d==0 and '}' in lj) or (not body and lj.rstrip().endswith(';')): break
                    j+=1
                ins.append((i,j,acc))
        for ch in l:
            if ch=='{': depth+=1; started=True
            elif ch=='}': depth-=1
        if started and depth==0: end=i; break
    pub=[(i,j) for i,j,a in ins if a=='protected']
    if not ins: log.write('%s\t%s::%s\tno_decl\n'%(o,tpl,mem)); continue
    if len(pub)!=len(ins): log.write('%s\t%s::%s\tnot_all_protected %s\n'%(o,tpl,mem,ins)); continue
    for i,j in sorted(pub,reverse=True):
        ind=re.match(r'^(\s*)',t[i]).group(1)
        t.insert(j+1,'protected:'); t.insert(i,'public:')
    open(p,'w',encoding='utf-8',newline='').write('\n'.join(t)); log.write('%s\t%s::%s\tedited %d\n'%(o,tpl,mem,len(pub)))
