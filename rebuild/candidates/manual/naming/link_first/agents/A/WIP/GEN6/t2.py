from tiers import *
O={l.split('\t')[0] for l in open(L+'/trk/OPEN.tsv')}
OP={}
for l in open(L+'/trk/OPEN.tsv'):
    p=l.rstrip('\n').split('\t'); OP[p[0]]=p
def nm(a): return SELF.get(a) or (('*'+OP[a][7]) if a in OP else '*?')
for x in T:
    if x['tier']!='mid': continue
    s=x['slots']
    print(x['t'],'dt',x['dt'],'|'.join(nm(s[i])[:95]+('!' if s[i] in O else '') for i in (0,2,16)),'| 7:',nm(s[7])[:60],'| 10:',nm(s[10])[:60])
