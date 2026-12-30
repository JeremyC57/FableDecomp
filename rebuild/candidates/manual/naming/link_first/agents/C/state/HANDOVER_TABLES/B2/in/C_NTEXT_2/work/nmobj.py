"""nmobj.py: names.tsv with the hash of the unnamed namespace that the objects have -> names_obj.tsv"""
import re
o=[]
for l in open('names.tsv'):
    r,n=l.rstrip('\n').split('\t')
    if '?A0x' in n: n=re.search(re.escape(re.split(r'\?A0x[0-9a-f]{8}',n)[0]).encode()+rb'\?A0x[0-9a-f]{8}[^\0]*',open(f'obj/n/{r}.obj','rb').read())[0].decode()
    o.append(f'{r}\t{n}\n')
open('names_obj.tsv','w').write(''.join(o))
