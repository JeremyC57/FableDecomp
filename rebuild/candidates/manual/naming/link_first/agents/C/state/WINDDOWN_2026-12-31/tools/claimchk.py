import sys,os,re
S=os.environ['S']; last={}
for l in open(S+'/wt_coord/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)<5: continue
    for a in re.sub(r'\b0x(?=[0-9a-fA-F]{8}\b)','',p[2]).replace(',',' ').split(): last[a.lower().replace('rebuild/include/','')]=(p[1],p[4],p[0],(p[5] if len(p)>5 else '')[:110])
for a in sys.argv[1:]:
    a=a.lower().replace('rebuild/include/','')
    if last.get(a,('',''))[:2]!=('C','claimed'): print(a,last.get(a,'none'))
