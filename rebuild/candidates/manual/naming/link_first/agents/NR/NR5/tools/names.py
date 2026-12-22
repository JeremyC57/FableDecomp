import os,sys,pickle
W='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_p2'; O=W[:-5]+'nr/NR5'
c=O+'/pdb.pkl'
if not os.path.exists(c):
    os.chdir(W); sys.path.insert(0,'tools/decomp_pipeline'); import naming_status as N
    ps=N.pdb_sets(); pickle.dump(ps,open(c,'wb'),4)
P=pickle.load(open(c,'rb'))
if __name__=='__main__':
    import re
    n=int(os.environ.get('N','12')); w=int(os.environ.get('WD','230'))
    for q in sys.argv[1:]:
        h=sorted(s for s in P if re.search(q,s)); print('##',q[:80],len(h))
        for s in h[:n]: print('  ',''.join({'egor':'E','fablewin':'F','egod':'D'}[x] for x in sorted(P[s])),s[:w])
