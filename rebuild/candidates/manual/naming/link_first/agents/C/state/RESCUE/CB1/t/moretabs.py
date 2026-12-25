"""moretabs.py FOLDERNAME: MORE/TN lines for readme_items.py: tables of FOLDER/tabs.tsv, with the rows of all.lst whose object defines them"""
import os,re,sys,struct; L=os.environ["L"]
D=L+'/v12/'+sys.argv[1]; T=[l.split() for l in open(D+'/tabs.tsv') if l.strip()]; A=open(D+'/all.lst').read().split(); R={}
for a in A:
    d=open(D+'/obj/%s.obj'%a,'rb').read(); p,c=struct.unpack_from('<II',d,8); st=d[p+18*c:]; i=0
    while i<c:
        e=d[p+18*i:p+18*i+18]; n=st[struct.unpack_from('<I',e,4)[0]:].split(b'\0',1)[0].decode() if e[:4]==b'\0\0\0\0' else e[:8].rstrip(b'\0').decode('latin-1')
        if struct.unpack_from('<h',e,12)[0]>0: R.setdefault(n,set()).add(a)
        i+=1+e[17]
def nice(n):
    m=re.match(r'\?\?_7\?\$(\w+)@[UV](\w+)@@@@6B@',n)
    if m: return '%s<%s>'%m.groups()
    n=re.sub(r'^\?\?_7(.*?)@@6B.*',r'\1',n); q=n.split('@'); return '::'.join(reversed(q))
print('MORE='+repr([(t,n if '?$' in n else re.sub(r'^\?\?_7(.*?)@@6B.*',r'\1',n),' '.join(sorted(R.get(n,())))) for n,t in T]))
print('TN='+repr({(n if '?$' in n else re.sub(r'^\?\?_7(.*?)@@6B.*',r'\1',n)):nice(n) for n,t in T}))
