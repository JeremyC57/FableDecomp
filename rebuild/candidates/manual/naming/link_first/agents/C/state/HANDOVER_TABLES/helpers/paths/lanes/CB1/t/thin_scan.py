from lib import *
for r in csv.DictReader(open(PL+'/C4/EDITS.tsv'),delimiter='\t'):
    if r['group']!='A2_thin_dtor': continue
    a=re.search(r'_([0-9a-f]{8})\.cpp',r['file_or_row'])[1]
    P=open(PL+'/C4/patches/%s.patch'%a).read(); par=re.search(r'\+#include "[^"]*_([0-9a-f]{8})\.cpp"',P)[1]
    g=pairs(a); pp=pairs(par); vt=[(s,t) for s,t in (pp[2] if pp else []) if s.startswith('??_7')]
    fl=[(s,t,[i for i in range(40) if dw(int(t,16)+4*i)==int(a,16)]) for s,t in vt]
    print(a,par,'fl:',flags(a),'|',flags(par),'|',r['old'][:50],r['new'],pdb(r['new']),pdb(r['new'].replace('??_G','??_E')),[(s,t) for s,t in g[2]] if g else None,fl if len(fl)<4 else [x for x in fl if x[2]], os.path.exists(PL+'/C4/patches/%s.patch'%par))
