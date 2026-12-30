import re; exec(open('pdbx.py').read().split('for f in os')[0])
b=open(D+'Ego_d.pdb','rb').read(); A=set()
for s in [b]+[s for s in streams(b) if len(s)>1000]: A|=set(re.findall(rb'[?_][A-Za-z0-9_@?$]{4,}',s))
open('pdbsyms_Ego_d.txt','wb').write(b'\n'.join(sorted(A))); print(len(A))
