# leafpos.py FILE... : a Leaf line that sits inside a multi-line title moves behind the title (before the first `// Key:` / `// Retail` line)
import re,sys
for f in sys.argv[1:]:
    L=open(f).read().split('\n')
    if not L[1].startswith('// Leaf:') or ' -- ' not in L[0]: continue
    j=2
    while j<len(L) and L[j].startswith('// ') and not re.match(r'^// ?([A-Z][\w /-]{0,28}(\([^)]*\))?:|Retail|PLAN|Plan |Naming|Name |Leaf|TU|The |Fidelity|One of|No callees|Out of|Byte)',L[j]): j+=1
    if j>2: x=L.pop(1); L.insert(j-1,x); open(f,'w').write('\n'.join(L)); print(f[-12:],'leaf after:',L[j-2][:110])
