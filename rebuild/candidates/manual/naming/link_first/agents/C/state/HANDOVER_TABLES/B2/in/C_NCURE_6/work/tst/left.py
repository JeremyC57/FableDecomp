import sys;sys.argv=['x']
import tg
for l in open('../co.tsv'):
    q=l.split('\t')
    if q[1]=='TEST_NEEDED' and q[0] not in tg.SPEC:print(q[0],end=' ')
print(len(tg.SPEC))
