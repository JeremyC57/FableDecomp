"""np.py KIT : rows whose patch gains shared headers or loses local classes (list for 'not a plain rename'); own patches (patches/) win over the assembled patch"""
import re,os,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; R=L+sys.argv[1]+'/'
P=open(R+'patch',errors='replace').read(); D={}
for b in re.split(r'(?m)^(?=diff --git )',P)[1:]: D[re.search(r'_([0-9a-f]{8})\.cpp',b).group(1)]=b
if os.path.isdir(R+'patches'):
    for x in [y for y in os.listdir(R+'patches') if '.test.' not in y]: D[x[:8]]=open(R+'patches/'+x,errors='replace').read()
out=set(open(R+'out.txt').read().split()) if os.path.exists(R+'out.txt') else set()
C=re.compile(r'(?:class|struct) (\w+)[^;]*\{|(?:class|struct) (\w+)$')
for a in sorted(D):
    if a in out: continue
    A=[l[1:] for l in D[a].split('\n') if l[:1]=='+' and l[:3]!='+++']; M=[l[1:] for l in D[a].split('\n') if l[:1]=='-' and l[:3]!='---']
    f=lambda X:{m.group(1) or m.group(2) for l in X if not l.strip().startswith('//') for m in [C.search(l.strip())] if m}
    i=[re.search(r'"([^"]+)"',l).group(1) for l in A if l.startswith('#include "')]; i=[x for x in i if '#include "%s"'%x not in '\n'.join(M)]
    g,n=f(M)-f(A),f(A)-f(M)
    if i or g or n: print('0x'+a.upper(),'| headers',', '.join(i) or '-','| gone',', '.join(sorted(g)) or '-','| new',', '.join(sorted(n)) or '-')
