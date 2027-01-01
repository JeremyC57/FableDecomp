"""pairs.py : the names that the 39 functions and the unwind rows use at the same place, head object against unit object -> HAND.tsv lines"""
import os,re; from lib7 import *
K=os.environ['L']+'/kit_C_STRONG_2C/'; N=[l.split('\t') for l in open(K+'names.tsv').read().split('\n') if l]
new=funcs(K+'o/u.obj'); P={}; T=0x400000
for q in N:
    a=q[0]; h=funcs(K+'headobj/%s.obj'%a)
    if q[3]=='same' :
        c=[n for n in h if n in new and len(h[n][1])==len(new[n][1]) and bytes(rd(int(a,16),4))[:1]==h[n][1][:1]]
        d=[l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1') if l.startswith(a+'\t')] or [re.search(r'(?m)^// Leaf: *(\S+)',open(__import__('glob').glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1').read())[1]]
        o=n=d[0]
    else: o,n=q[3][5:].split('  ->  ')
    if o=='?': o='??1SPair_00c1adb0@@QAE@XZ'
    if o not in h: print('head object has no',a,o); continue
    if o!=n: P[(a,o,n,a)]=1
    for x,y in zip(h[o][2],new[n][2]):
        if x[0]!=y[0]: print('PLACE',a,x,y); break
        if x[2]!=y[2] and not re.match(r'(\$|__ehhandler|\?\?_C|_\$)',x[2]):
            b=rd(int(a,16)+x[0],4); v=struct.unpack('<I',b)[0]; t=v if x[1]==6 else (int(a,16)+x[0]+4+v)&0xffffffff; P[(a,x[2],y[2],'%08x'%t)]=1
# IDENT: the two interface tables have no table line yet; old == new asks the builder for one
for n,x in (('??_7?$IMapNodeAllocator@U?$PKCTRRedblackMapNode@KPAUSOpenFile@@@@@@6B@','012b2fc0'),('??_7?$PKCQueue@USFileRequest@@@@6B@','012b3084')): P[('00c1ac40',n,n,x)]=1
# the handler thunk carries the name of its function: two functions with unwind code change their name (map only, no address)
for a,own in (('00c1adb0',('00c1adb0','012121e0')),('00c1b030',('00c1b030','01212240','01212248'))):
    o,n=next((x[1],x[2]) for x in P if x[0]==x[3]==a)
    for w in own: P[(w,'__ehhandler$'+o,'__ehhandler$'+n,'')]=1
open(K+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(p)+'\n' for p in sorted(P)))
