import os,sys,collections,json
S='/tmp/claude-0/s/998039617953/scratchpad'
C=S+'/census/cache'
inv=collections.defaultdict(set)
for fn in os.listdir(C):
    row=fn[:8]
    for l in open(os.path.join(C,fn)):
        if l.startswith('#'): continue
        p=l.rstrip('\n').split('\t')
        if len(p)>=2 and len(p[1])==8: inv[p[1]].add((row,p[0]))
json.dump({k:sorted(v) for k,v in inv.items()},open('inv.json','w'))
print(len(inv))
