from pick import *
import random,difflib
random.seed(int(os.environ.get('SD','1')));pat=os.environ['PAT'];S=[f for f,b in B_.items() if any(pat in o for o in b['origin'][-1:]) and ready(f)]
print(len(S),collections.Counter(re.sub(r'[\w:]+ -> .*|[0-9a-f]{8}.*','',o)[:40] for b in B_.values() for o in b['origin']).most_common(20))
for f in random.sample(S,min(len(S),int(os.environ.get('N','4')))):
    print('#####',Q.fa(f),[o[:140] for o in B_[f]['origin']])
    for l in list(difflib.unified_diff(ready(f).split('\n'),B_[f]['text'].split('\n'),n=0,lineterm=''))[2:36]:print('     ',l[:210])
