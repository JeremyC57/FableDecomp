# audio library: does an ordinary (certainly strong) function ever stand inside a block of on-demand functions?  Uses trace-file evidence: none needed; lists for ADDR.. the neighbours of certain kind.
import re,sys
N={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if re.match('^00c[0-9a-f]{5}$',p[0]) and len(p)>1 and p[1]: N[int(p[0],16)]=p[1]
A=sorted(N)
def kind(n):
    if n.startswith('??_G') or n.startswith('??_E') or 'eletingDestructor' in n or '_deleting_' in n: return 'G'
    return 'T' if '?$' in n.split('@@')[0] else 'o'
import bisect
for x in sys.argv[1:]:
    v=int(x,16); i=bisect.bisect_left(A,v); print('%s in %s'%(x,N.get(v,'?')[:60]),'|',''.join(('[%s]' if a==v else '%s')%kind(N[a]) for a in A[max(0,i-14):i+15]))
