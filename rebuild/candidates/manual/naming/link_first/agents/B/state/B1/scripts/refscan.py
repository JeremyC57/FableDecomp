import pickle,struct,os,collections
X=pickle.load(open('xref.pkl','rb'))
d=open(os.environ['FABLE_EXE'],'rb').read()
rows=[l.rstrip('\n').split('\t') for l in open('g1.tsv')]
cnt=collections.Counter()
addrs={int(r[0],16) for r in rows}
# dword index
import re
dw=collections.Counter()
for i in range(0,len(d)-3):
    pass
