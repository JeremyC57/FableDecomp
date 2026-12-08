# addoptin.py <header> <anchor-substring> <block-file>: insert block lines after the (unique) anchor line; pin every later plain
# FABLE_STATIC_ASSERT( at its old line number (FABLE_STATIC_ASSERT_AT(<old>, ...) // pinned at its old line (BEH55)).
import sys,re
h,anchor,bf=sys.argv[1:4]; L=open(h).read().split('\n'); B=open(bf).read().rstrip('\n').split('\n')
idx=[i for i,l in enumerate(L) if anchor in l]; assert len(idx)==1,(anchor,idx); i=idx[0]
out=L[:i+1]
for j in range(i+1,len(L)):
    l=L[j]
    m=re.match(r'^(\s*)FABLE_STATIC_ASSERT\((.*)\);(.*)$',l)
    if m: l='%sFABLE_STATIC_ASSERT_AT(%d, %s);%s   // pinned at its old line (BEH55)'%(m.group(1),j+1,m.group(2),m.group(3))
    out.append(l) if j>i else None
out=L[:i+1]+B+[ (lambda l,j: (lambda m: '%sFABLE_STATIC_ASSERT_AT(%d, %s);%s   // pinned at its old line (BEH55)'%(m.group(1),j+1,m.group(2),m.group(3)) if m else l)(re.match(r'^(\s*)FABLE_STATIC_ASSERT\((.*)\);(.*)$',l)))(L[j],j) for j in range(i+1,len(L))]
open(h,'w').write('\n'.join(out)); print(h.split('/')[-1],'inserted',len(B),'after line',i+1)
