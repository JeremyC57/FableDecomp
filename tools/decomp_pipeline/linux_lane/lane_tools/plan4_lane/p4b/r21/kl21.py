import re,collections,difflib,sys
sys.path.insert(0,'tools/decomp_pipeline'); import naming_status as N
pdb=N.pdb_names()
M=re.compile(r'^\?(\w+)@\?\$(\w+)@.*@std@@([A-Z])([AB]?)E')
acc=collections.defaultdict(collections.Counter)
for n in pdb:
    m=M.match(n)
    if m: acc[(m.group(2),m.group(1))][m.group(3)+m.group(4)]+=1
S='/tmp/claude-0/s/998039617953/scratchpad'
c=collections.Counter(); out=open(S+'/p4b/r21/kl21.tsv','w')
for l in open(S+'/p4b/r21/scope_C5.tsv'):
    f=l.rstrip('\n').split('\t')
    if f[2]!='std_key_letters' or not f[3].startswith(('B','C')): continue
    a,self=f[0],f[5]; oth=[y for y in f[6:] if y!=self]
    if len(oth)!=1: c['multi']+=1; continue
    y=oth[0]; mx,my=M.match(self),M.match(y)
    if not mx or not my or (mx.group(1),mx.group(2))!=(my.group(1),my.group(2)): c['notmember']+=1; out.write(a+'\tnotmember\t\t'+self+'\t'+y+'\n'); continue
    lx,ly=mx.group(3)+mx.group(4),my.group(3)+my.group(4)
    if lx==ly: c['acc_same_other_diff']+=1; out.write(a+'\tother\t\t'+self+'\t'+y+'\n'); continue
    p=acc.get((mx.group(2),mx.group(1)),{})
    if lx in p and ly not in p: k='self_right'
    elif ly in p and lx not in p: k='table_right'
    else: k='undecided'
    c[k]+=1; out.write('\t'.join([a,k,str(dict(p)),self,y])+'\n')
print(c)
