import json,glob,sys,os
R=os.environ['W'].rstrip('/')+'/rebuild/candidates/manual/naming/link_first/agents/C/state/COPY_RESEARCH/'
for p in sorted(glob.glob(R+'root/tmp1/cp/out/*.jsonl')+glob.glob(R+'more/*.jsonl')+[R+'root/tmp1/cp/mech/a/result.jsonl']):
    for l in open(p):
        for a in sys.argv[1:]:
            if a in l: print('##',a,p[len(R):].split('/')[-1],l.strip()[:900]); break
