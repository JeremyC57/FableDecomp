import glob
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def edit(p,*L):
    t=open(p).read()
    for a,b in L: assert t.count(a)==1,(p,a[:60],t.count(a)); t=t.replace(a,b)
    open(p,'w').write(t)
edit(row('00cb0f10'),('''#define FABLE_RETAIL_CCRITSEC_DTOR
#include "engine/CBaseVideoRenderer.h"

struct CNode_00cb0f10 { };

struct CNodeList_00cb0f10 {                // +0xc, 0x18 bytes
    CNode_00cb0f10* m_pHead;               // +0
    unsigned char _body[0x14];
    CNode_00cb0f10* Remove(CNode_00cb0f10** cursor);   // 0x00CB1380
    void Clear();                          // 0x00CB1340
    ~CNodeList_00cb0f10();                 // 0x00CB1890
};
''','''#define FABLE_RETAIL_CCRITSEC_DTOR
#include "engine/CBaseVideoRenderer.h"
// wxutil.h: the thread queue is a CGenericList<CMsg> (engine/CBaseList.h, the SDK's wxlist.h). GetNext is CBaseList::GetNextI 0x00CB1380,
// RemoveAll 0x00CB1340, and the member's destructor ~CBaseList 0x00CB1890.
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseList.h"

class CMsg;
'''),('    CNodeList_00cb0f10 m_nodes;            // +0xc','    CGenericList<CMsg> m_ThreadQueue;      // +0xc'),
('''    CNode_00cb0f10* cursor = m_nodes.m_pHead;
    while (cursor)
        delete m_nodes.Remove(&cursor);
    m_nodes.Clear();
''','''    POSITION pos = m_ThreadQueue.GetHeadPosition();
    while (pos) {
        CMsg* pMsg = m_ThreadQueue.GetNext(pos);
        delete pMsg;
    }
    m_ThreadQueue.RemoveAll();
'''))
open(row('00cb0ca0'),'w').write('''// CGenericList<CMsg>::~CGenericList() -- compiler-generated: jump to ~CBaseList
// Leaf: ??1?$CGenericList@VCMsg@@@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB0CA0, 5 bytes: jmp to CBaseList::~CBaseList 0x00CB1890.
// Identity: the destructor of CMsgThread::m_ThreadQueue (wxutil.h, wxlist.h: the class template adds nothing to CBaseList). Its only reference is the
//   unwind funclet 0x012173A0 of ~CMsgThread 0x00CB0F10, which destroys the member at +0x0c; the destructor itself has the body expanded.
// Thin row: the unit of ~CMsgThread emits it. Included below with no code of its own.
#include "../src/compiled/00/cb/unattributed_CAudioWorker00cb0f10dtor_00cb0f10.cpp"
''')
