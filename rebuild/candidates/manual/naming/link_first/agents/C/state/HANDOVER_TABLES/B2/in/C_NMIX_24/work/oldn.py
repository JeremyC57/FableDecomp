import re
def code(t): return re.sub(r'//[^\n]*','',t)
for r in open('rows.txt').read().split():
    h=open(f'head/{r}.cpp',encoding='latin-1').read(); s=open(f'src/{r}.cpp',encoding='latin-1').read(); c=code(s); cm='\n'.join(re.findall(r'//[^\n]*',s))
    ids=set(re.findall(r'\b[A-Za-z_]\w{3,}\b',code(h)))-set(re.findall(r'\w+',c))
    for l in cm.split('\n'):
        if l.startswith('// Leaf'): continue
        b=[i for i in ids if re.search(r'\b%s\b'%i,l) and (re.search(r'(class|struct|::|\b)%s'%i,h)) and re.search(r'[A-Z_]',i)]
        if b: print(r,sorted(b),'|',l[:230])
