from engine import *
import random
random.seed(4)
R=pickle.load(open(BD+'ex.pkl','rb'))
for k in('not referred to under a known name; unkn','no decided name','own bytes none','the object still holds the old name ',''):
    print('##',k,len(R[k]))
    for e in random.sample(R[k],min(12 if k[:3]=='not' else 6,len(R[k]))):print('  ',e[0],e[1],'|',e[2][40:200] if k[:3]=='not' else e[2][:120],'|',e[3])
print(collections.Counter(e[1] for e in R['no decided name']).most_common(12))
