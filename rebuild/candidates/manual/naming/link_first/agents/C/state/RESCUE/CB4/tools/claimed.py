# claimed.py ROWFILE...: who holds each row by exact address (claims_of.newest over the three branches' claims files); C's rows are counted, the others listed
import os,sys,re,collections; L=os.environ['L']; sys.path.insert(0,os.environ['S']+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator'); import claims_of as Q, subprocess
for x,b in (('a','FullDecomp'),('b','FullDecomp-B'),('c','FullDecomp-C')):   # the claims files of the three branches, fresh at each run
    open(L+'/cl_%s.tsv'%x,'wb').write(subprocess.run(['git','-C',os.environ['S']+'/wt_cb4_t','show','origin/'+b+':rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'],capture_output=True,check=True).stdout)
n=Q.newest([L+'/cl_a.tsv',L+'/cl_b.tsv',L+'/cl_c.tsv'])
for f in sys.argv[1:]:
    d=collections.defaultdict(list)
    for r in sorted(set(re.findall(r'\b0[01][0-9a-f]{6}\b',open(f).read()))):
        q=n.get(r); d['no line' if not q else q[1]+' '+q[4].strip()].append(r)
    print(os.path.basename(f)); [print('  ',k,len(v),'' if k=='C claimed' else ' '.join(v[:400])) for k,v in sorted(d.items())]
