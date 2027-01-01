"""mkthin.py : the 17 thin rows and CATALOG_EDITS.tsv from HEAD's rows"""
import sys,os,re; K=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,os.environ['KEEP']); from lib7 import *
U='00c006a0'; R='00c00600 00c00630 00c006a0 00c00ae0 00c00d50 00c00dd0 00c00e60 00c00fd0 00c01090 00c011a0 00c013c0 00c01750 00c01b60 00c01f90 00c021c0'.split(); F='/O2 /Oy /W3 /GS /TC'; E=[]
CALLS=dict.fromkeys('00c00ae0 00c01b60 00c01f90 00c021c0'.split(),'__cdecl'); CALLS.update(dict.fromkeys('00c011a0 00c013c0 00c01750'.split(),'static in deflate.c; __cdecl, because configuration_table holds its address'))
FIRST={'00c01f90':'// z_deflateInit2_(z_streamp strm, int level, int method, int windowBits, int memLevel, int strategy, const char* version, int stream_size) -- zlib 1.2.1 deflate.c: check the arguments, allocate the state, its window, hash chains and buffers, and reset the stream'}
for a in R:
    c=C()[a]; old=c.get('CompilerFlags') or '-'
    if old!=F: E.append((a,'CompilerFlags',old,F))
    if a==U: continue
    h=open(W+'rebuild/src/compiled/'+c['Source'],encoding='utf-8').read().split('\n')
    p=[x for x in h if x.startswith('// Vendor-proof:')]; l=[x for x in h if x.startswith('// Leaf:')]; assert len(p)==len(l)==1,a
    n=re.search(r'(\d+) bytes verified against Fable.exe 0x([0-9A-F]{8})',p[0]); assert n.group(2).lower()==a
    conv=CALLS.get(a) or 'static in deflate.c, so VC7.1 chooses the registers of its arguments'
    t='\n'.join([FIRST.get(a) or h[0].replace('// _global::','// '),p[0],l[0],'// Flags: /GS /TC','// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes, %s.'%(a.upper(),n.group(1),conv),
      '// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.','#include "../src/compiled/%s"'%C()[U]['Source'],''])
    q=K+'/st/rebuild/src/compiled/'+c['Source']; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='utf-8',newline='\n').write(t)
open(K+'/CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join('\t'.join(e)+'\n' for e in E)); os.makedirs(K+'/extra',exist_ok=True); open(K+'/extra/CATALOG_EDITS.tsv','w').write(open(K+'/CATALOG_EDITS.tsv').read())
open(K+'/rows','w').write('\n'.join(R)+'\n'); open(K+'/st/rows','w').write('\n'.join(R)+'\n'); print(len(E),'catalog lines')
