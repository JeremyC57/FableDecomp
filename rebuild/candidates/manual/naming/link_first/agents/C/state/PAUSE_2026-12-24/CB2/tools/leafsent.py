"""leafsent.py PATCH README: replaces the '**Changed `// Leaf:` comments.**' paragraph by the lists read from PATCH"""
import re,sys
d={};fl=set();cur=None
for l in open(sys.argv[1],errors='replace'):
    if l.startswith('+++'): cur=(re.search(r'_(00[0-9a-f]{6})\.cpp',l) or [None,None])[1]
    elif re.match(r'[-+]// Leaf:',l): d.setdefault(cur,set()).add(l[0])
    elif re.match(r'[-+]// Flags:',l): fl.add(cur)
f=lambda s: ', '.join('0x'+a.upper() for a in sorted(k for k,v in d.items() if v==s and k))
a,b,c=f({'+','-'}),f({'+'}),f({'-'})
s="**Changed `// Leaf:` comments.** They follow the names of the kit."+(" Another spelling: %s."%a if a else '')+(" A new line: %s."%b if b else '')+(" The line is gone: %s."%c if c else '')
s+=" No `// Flags:` line changes." if not fl else " Changed `// Flags:` lines: "+', '.join('0x'+x.upper() for x in sorted(fl))+"."
t=open(sys.argv[2]).read(); t,n=re.subn(r'\*\*Changed `// Leaf:` comments\.\*\*[^\n]*',lambda m:s,t)
if n==0: t=t.replace('## Landing',s+'\n\n## Landing',1)
open(sys.argv[2],'w').write(t); print(n,s)
