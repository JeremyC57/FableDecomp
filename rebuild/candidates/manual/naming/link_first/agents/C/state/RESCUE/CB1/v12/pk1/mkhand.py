"""mkhand.py: hand.tsv + the unwind rows that include an edited parent -> hand2.tsv (lines with target '-')"""
import os,re
L=os.environ['L']; D=L+'/v12/pk1/'; Q=[l.rstrip('\n').split('\t') for l in open(D+'hand.tsv') if not l.startswith('#')]; B={}
for q in Q: B.setdefault(q[0],[]).append(q)
import glob
SELF={l.split('\t')[0]:l.split('\t')[1] for l in open(sorted(glob.glob(L+'/v12/kt/head_*'))[0]+'/rebuild/oracles/self_symbols.tsv',encoding='latin-1')}
out=['\t'.join(q) for q in Q]; U={}
for l in open(L+'/pm/pk1_inc.txt'):
    m=re.match(r'rebuild/src/compiled/\S*_([0-9a-f]{8})\.cpp:\d+:.*_([0-9a-f]{8})\.cpp',l)
    if m and m[1] not in B: U.setdefault(m[1],m[2])
for u,p in sorted(U.items()):
    old=new=None
    for q in B.get(p,[]):
        if q[0]==q[3]: old,new=q[1],q[2]
    if old!=new and u<'01200000':
        out.append('\t'.join((u,SELF[u],SELF[u],u))); out.append('\t'.join((u,old,new,'-')))
    elif old!=new:
        out.append('\t'.join((u,old,new,u))); out.append('\t'.join((u,'__ehhandler$'+old,'__ehhandler$'+new,'-'))); 
        if '\t'.join((p,'__ehhandler$'+old,'__ehhandler$'+new,'-')) not in out: out.append('\t'.join((p,'__ehhandler$'+old,'__ehhandler$'+new,'-')))
    for q in B.get(p,[]):
        if q[0]!=q[3] and q[1]!=q[2]: out.append('\t'.join((u,q[1],q[2],'-')))
open(D+'hand2.tsv','w').write('\n'.join(out)+'\n'); print(len(U),'unwind/thin rows outside',len(out),'lines')
