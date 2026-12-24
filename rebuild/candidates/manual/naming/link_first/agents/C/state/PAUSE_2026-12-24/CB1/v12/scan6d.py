from lib import *
import cmpx,itertools
from concurrent.futures import ThreadPoolExecutor as TP
a='006d41f0'; s=src(a); t=open(W+'/'+s).read(); leaf=re.search(r'^// Leaf: (\S+)',t,re.M)[1]; d=os.path.dirname(s)
t=t.replace('#include "engine/CCharString_TextEqualsExpanded.h"\n','').replace('CCharStringTextEqualsExpanded(parser.ReadAsSymbol(), "(")','(parser.ReadAsSymbol() == "(")')
V={'p32body':'#define FABLE_RETAIL_ACTION_INPUT_STRING_COMPARISON_PASS32\n#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY\n','zerobody':'#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO\n#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY\n','zero':'#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO\n'}
i=t.index('    if (parser.ReadAsSymbol() == ",")'); t=t[:i]+'''    if (!(parser.ReadAsSymbol() == ","))
        return;
    CPersistTraitsSLONG::TransferIn(context, parser, value.second);
    if (!(parser.ReadAsSymbol() == ")"))
        return;
}
'''
U=t.replace('CPersistTraitsSLONG::TransferIn(context, parser, value.second);','{ long second; CPersistTraitsSLONG::TransferIn(context, parser, second); value.second = second; }')
t=U
fo='#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ\n'
J=[]
for k,v in V.items():
    for f in (0,1):
        x=t.replace('#include "fable_string.h"\n',v+'#include "fable_string.h"\n')
        if f: x=x.replace(fo,'')
        p='%s/zt_%s_%d_%s.cpp'%(d,k,f,a); open(W+'/'+p,'w').write(x)
        for fl in ['']+['/d2inlT%d'%n for n in (40,52,60,64,68,72,80,100,120,130,140,145,147,148,150,160,170,185,200,230)]+['/d2inlT145 /d2inlS15','/d2inlS76','/d2inlS80']: J.append((k,f,fl,p))
def go(j):
    k,f,fl,p=j; o=L+'/v12/cx/z_%s_%d_%s.obj'%(k,f,fl.replace('/',''))
    r=cc(p,o,fl)
    if r[0]: return j,r[1][-150:]
    c=cmpx.cmpr(a,o,leaf); os.remove(o); return j,c
with TP(3) as ex:
    seen={}
    for j,c in ex.map(go,J): seen.setdefault((j[0],j[1],str(c)),[]).append(j[2])
for k,v in seen.items(): print(k,v)
import glob
for f in glob.glob(W+'/'+d+'/zt_*'): os.remove(f)
