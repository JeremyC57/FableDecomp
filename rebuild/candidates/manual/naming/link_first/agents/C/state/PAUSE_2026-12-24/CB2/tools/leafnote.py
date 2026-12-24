import sys
K,txt=sys.argv[1],sys.argv[2]
p=sys.argv[3]+'/'+K+'/README.md'; t=open(p).read(); assert 'Changed `// Leaf:` comments' not in t
m='## Landing'; assert t.count(m)==1
open(p,'w').write(t.replace(m,'**Changed `// Leaf:` comments.** '+txt+'\n\n'+m))
