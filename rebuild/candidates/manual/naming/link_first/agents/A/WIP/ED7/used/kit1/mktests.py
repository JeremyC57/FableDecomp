"""mktests.py : writes the tests of the seven search rows into st/rebuild/tests from common.h + map.h / list.h / heap.h + rows/ROW.h"""
import os,sys,glob; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
K=L7+'kit_C_USED_1/'; rd_=lambda f: open(K+f).read()
for p in sorted(glob.glob(K+'rows/*.h')):
    a=os.path.basename(p)[:-2]; t=open(p).read(); h,rest=t.split('\n',1); k,body=rest.split('\n',1); assert h.startswith('//T ') and body.rstrip().endswith('//E')
    pre=rd_('common.h')+{'//M':rd_('map.h'),'//L':rd_('heap.h')+rd_('list.h'),'//MH':rd_('heap.h')+rd_('map.h')}[k]
    if k=='//L': pre=pre.replace('extern "C" const float* __fastcall PositionOf(const Thing* t) { return t->Pos; }\n','')
    o='// Behaviour test for 0x%s, %s\n'%(a.upper(),h[4:])+pre+body.rstrip()[:-3]+'    printf(g_fails ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n");\n    return g_fails ? 1 : 0;\n}\n'%(a,a)
    q=K+'st/rebuild/tests/'+C()[a]['TestSource']; os.makedirs(os.path.dirname(q),exist_ok=True); assert C()[a]['PassPattern'] in o,(a,C()[a]['PassPattern']); open(q,'w').write(o); print(a,len(o))
