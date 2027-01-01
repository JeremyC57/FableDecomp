"""mkthin.py : the 17 thin rows and CATALOG_EDITS.tsv from HEAD's rows"""
import sys,os,re; K=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,os.environ['KEEP']); from lib7 import *
U='00c057d0'; R='00c03ee0 00c03f50 00c04020 00c04260 00c04340 00c04850 00c04b70 00c04f90 00c05040 00c050c0 00c05130 00c051c0 00c05230 00c052c0 00c054c0 00c05530 00c055d0 00c057d0'.split(); F='/O2 /Oy /W3 /GS /TC'; E=[]
CALLS={'00c051c0':'__cdecl','00c05530':'__cdecl','00c055d0':'__cdecl','00c057d0':'__cdecl'}
for a in R:
    c=C()[a]; old=c.get('CompilerFlags') or '-'
    if old!=F: E.append((a,'CompilerFlags',old,F))
    if a==U: continue
    h=open(W+'rebuild/src/compiled/'+c['Source'],encoding='utf-8').read().split('\n')
    p=[x for x in h if x.startswith('// Vendor-proof:')]; l=[x for x in h if x.startswith('// Leaf:')]; assert len(p)==len(l)==1,a
    n=re.search(r'(\d+) bytes verified against Fable.exe 0x([0-9A-F]{8})',p[0]); assert n.group(2).lower()==a
    conv=CALLS.get(a) or 'static in trees.c, so VC7.1 chooses the registers of its arguments'
    t='\n'.join([h[0].replace('// _global::','// '),p[0],l[0],'// Flags: /GS /TC','// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes, %s.'%(a.upper(),n.group(1),conv),
      '// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.','#include "../src/compiled/%s"'%C()[U]['Source'],''])
    q=K+'/st/rebuild/src/compiled/'+c['Source']; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='utf-8',newline='\n').write(t)
open(K+'/CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join('\t'.join(e)+'\n' for e in E)); os.makedirs(K+'/extra',exist_ok=True); open(K+'/extra/CATALOG_EDITS.tsv','w').write(open(K+'/CATALOG_EDITS.tsv').read())
open(K+'/rows','w').write('\n'.join(R)+'\n'); open(K+'/st/rows','w').write('\n'.join(R)+'\n'); print(len(E),'catalog lines')
