from common import *
P=load_pdb();CL=claims();c=lambda s:''.join(x[0] for x in sorted(P.get(s,()))) or '-'
for i,d in enumerate(inp()):
    if d['addr']=='00f35b40' and d['used'].endswith('@UAE@XZ'):continue
    h=[r for r in [d['addr']]+d['rows'].split() if r in CL]
    print('#%d %s [%s] L[%s] %s\n    U[%s] %s\n    rows %s%s%s'%(i,d['addr'],own(d['addr'])==d['landed'] and 'own' or 'OWN='+str(own(d['addr'])),c(d['landed']),d['landed'],c(d['used']),d['used'],d['rows'],' OUT='+d['outside'] if d['outside']!='0' else '',' HELD='+','.join('%s:%s'%(r,CL[r][1]) for r in h) if h else ''))
