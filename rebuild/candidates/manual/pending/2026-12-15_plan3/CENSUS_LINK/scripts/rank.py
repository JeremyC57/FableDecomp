import sys,collections,re
L=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]; h=L[0]; R=[dict(zip(h,r)) for r in L[1:]]
SP={'0':'ctor','1':'dtor','_G':'deleting dtor','_E':'vector deleting dtor','4':'operator=','8':'operator==','A':'operator[]'}
def fam(s):
    m=re.match(r'^\?\?(_G|_E|[0-9A-Z])(\?\$)?([A-Za-z_0-9]+)@',s)
    if m: return '%s %s'%(SP.get(m.group(1),'op'+m.group(1)), m.group(3))
    m=re.match(r'^\?\?\$([A-Za-z_0-9]+)@',s)
    if m: return m.group(1)+'<>'
    m=re.match(r'^\?([A-Za-z_0-9]+)@(\?\$)?([A-Za-z_0-9]+)@',s)
    if m: return '%s::%s'%(m.group(3),m.group(1))
    return s[:30]
order=['size mode (compile flags)','out-of-line inline body','stand-in body','other']
n2=lambda s: bool(re.match(r'\?\?\$Get(Sub)?Def@',s))
out=[]
for g in order:
    rs=[r for r in R if r['group']==g]
    out.append('## %s: %d symbols (%d GetDef / GetSubDef, N2\'s)'%(g,len(rs),sum(n2(r['symbol']) for r in rs)))
    for c,n in collections.Counter(r['cause'] for r in rs).most_common(): out.append('  cause %s: %d'%(c,n))
    for f,n in collections.Counter(fam(r['symbol']) for r in rs).most_common(12): out.append('    %4d  %s'%(n,f))
print('\n'.join(out))
