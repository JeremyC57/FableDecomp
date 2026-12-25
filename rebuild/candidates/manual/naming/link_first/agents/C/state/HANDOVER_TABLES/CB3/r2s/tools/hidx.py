"""hidx.py: work/hidx.pkl {class (short name): [headers of include/engine that define it]}"""
import os,re,pickle,collections
S=os.environ['S']; d=S+'/wt_gen/rebuild/include/engine/'; o=collections.defaultdict(list)
for f in sorted(os.listdir(d)):
    if f.endswith('.h'):
        z=set()
        for l in open(d+f,errors='replace'):
            m=re.match(r'\s*(?:class|struct)\s+(?:FABLE_\w+\s+)?(\w+)\s*(:[^;]*)?(\{|$)',l)
            if m and ';' not in l.split('{')[0]: z.add(m.group(1))
        for x in z: o[x].append('engine/'+f)
pickle.dump(dict(o),open(S+'/research/RS2/work/hidx.pkl','wb')); print(len(o))
