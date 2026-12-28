import re,collections
n=collections.Counter();ex=collections.defaultdict(list)
for l in open('HOW.tsv',errors='surrogateescape').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[2] in('how','check') and '/src/' not in q[0] and '/tests/' not in q[0]:
        w=re.sub(r'\b[0-9a-fA-F]{8}\b','#',q[3]);k=re.sub(r'\d+','N',w)[:60];n[k]+=1;ex[k].append((q[0].replace('rebuild/include/',''),q[1],q[3][:300]))
print(sum(n.values()));
for k,c in n.most_common(200):
    print(c,'|',*ex[k][0])
