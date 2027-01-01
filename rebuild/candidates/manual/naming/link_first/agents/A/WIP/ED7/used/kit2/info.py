import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
K=L7+'kit_C_USED_2/'
for a in A:
    o=Ob(K+'st/on/%s.obj'%a); print('##',a)
    for n in o.fn: print('  F',compare(o,n,sorted(T[n])[0])[0] if n in T else '?', ','.join(sorted(T.get(n,()))),n[:130], len(o.code(n)[0]))
    for u in sorted({o.sy[i][0] for s in o.sec.values() if not s[0].startswith('.debug') for _,i,_t in s[2] if o.sy[i][2]==0}): print('  U',','.join(sorted(T.get(ah(u),()))) or '-',u[:130])
