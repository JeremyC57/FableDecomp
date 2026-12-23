"""mutants.py : every wrong body must FAIL the row's test. The row's source (and libpk/CItem.h, for the bodies that stand there) is put into the test text with one change; nothing in the tree is touched"""
import os,re,subprocess,sys,glob
from pathlib import Path
W=os.environ['W']; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
D=Path(os.environ['L']+'/it2/mut'); D.mkdir(exist_ok=True); e=V.env(); ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); H=open('rebuild/include/libpk/CItem.h').read(); bad=0
R=[]
def m(a,x,y,w='row'): R.append((a,w,x,y))
m('00c1ec60','return g_EmptyCString;','static long other; return *reinterpret_cast<const CString*>(&other);')
m('00c1edc0','return -1','return 0'); m('00c1edd0','return -1','return 1')
for a,k in (('00c1f690','m_hash'),('00c1f6a0','m_hash'),('00c1f770','m_key'),('00c1f780','m_key')): m(a,'&'+k,'&m_table'); m(a,'return &'+k,'return *(void**)&'+k)
for a in ('00c1f6b0','00c1f790'): m(a,'return &m_table','return 0'); m(a,'return &m_table','return reinterpret_cast<CItemTable*>(this)')
m('00c1f6c0','return 2','return 3'); m('00c1f7a0','return 1','return 2')
for a,c,k in (('00c1fea0','CHashedItem','m_hash'),('00c1fef0','CKeyedItem','m_key')):
    for b in (k+' = 0;','m_table.m_pEntry = 0;'): m(a,'    virtual ~%s() { } '%c,'    virtual ~%s() { %s } '%(c,b),'hdr')
m('00c202f0','()\n{\n}','()\n{\n    m_hash = 0;\n}'); m('00c202f0','()\n{\n}','()\n{\n    m_name.~CString();\n}'); m('00c202f0','    virtual ~CHashedItem() { } ','    virtual ~CHashedItem() { m_hash = 0; } ','hdr'); m('00c202f0','    virtual ~CSingleItemTable() { } ','    virtual ~CSingleItemTable() { m_pEntry = 0; } ','hdr')
m('00c35170','m_pEntry(0)','m_pEntry(reinterpret_cast<CTableEntry*>(this))'); m('00c35180','0x10100','0x10101')
m('00c350f0','row > 0','row > 1'); m('00c350f0','row > 0','static_cast<long>(row) > 0'); m('00c350f0','return -2','return -1'); m('00c350f0','if (m_pEntry)\n        return -1;\n',''); m('00c350f0','    m_pEntry = entry;\n',''); m('00c350f0','return 0;','return 1;')
for a in ('00c35120','00c35130'): m(a,'m_pEntry != 0','m_pEntry == 0'); m(a,'return m_pEntry != 0','return 1')
for a in ('00c35140','00c35150'): m(a,'return m_pEntry','return 0'); m(a,'return m_pEntry','return reinterpret_cast<CTableEntry*>(&m_pEntry)')
m('00c35160','    m_pEntry = 0;\n','')
X='    virtual ~CItem() { }                            // slot 8: 0x00C1ED90'; Y='    virtual ~CItemTable() { }                                                    // slot 11: 0x00C1EDE0'
for a in ('00c1ed80','00c1ed90'): m(a,X,X.replace('{ }','{ reinterpret_cast<long*>(this)[1] = 0; }'),'hdr')
for a in ('00c1edb0','00c1ede0'): m(a,Y,Y.replace('{ }','{ reinterpret_cast<long*>(this)[1] = 0; }'),'hdr')
m('00c1f540','    virtual ~CSingleItemTable() { } ','    virtual ~CSingleItemTable() { m_pEntry = 0; } ','hdr')
# the deleting destructors are the compiler's: a table with one slot more or less must be noticed, and so must a class whose destructor is not virtual
m('00c1feb0','    virtual unsigned long GetKeyType() = 0;         // slot 4\n','    virtual unsigned long GetKeyType() = 0;\n    virtual void Extra() { }\n','hdr'); m('00c1fed0','    virtual unsigned long GetKeyType() = 0;         // slot 4\n','    virtual unsigned long GetKeyType() = 0;\n    virtual void Extra() { }\n','hdr')
m('00c35190','    virtual unsigned long GetRowCount() = 0;                                     // slot 5\n','    virtual unsigned long GetRowCount() = 0;\n    virtual void Extra() { }\n','hdr')
only=sys.argv[1:]
for i,(a,w,x,y) in enumerate(R):
    if only and a not in only: continue
    src=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read(); b=ps[ps.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda k:re.search(r"\b%s = '([^']*)'"%k,b)[1]
    h=H
    if w=='row': assert src.count(x)==1,(a,x,src.count(x)); src=src.replace(x,y)
    else: assert h.count(x)==1,(a,x,h.count(x)); h=h.replace(x,y)
    s2=src.replace('#include "libpk/CItem.h"\n','\n'+h+'\n'); t=open('rebuild/tests/'+g('TestSource')).read(); n=re.sub(r'#include "\.\./src/[^"]*"\n',lambda _:s2+'\n',t,count=1); assert n!=t
    r=V.behaviour_of(n,a,g('PassPattern'),D,e); ok=r=='FAIL'; bad+=not ok; print('ok ' if ok else 'BAD',a,w,repr(x.strip()[:46]),'->',repr(y.strip()[:60]),r,flush=True)
print(len(R),'mutants,',bad,'wrong')
