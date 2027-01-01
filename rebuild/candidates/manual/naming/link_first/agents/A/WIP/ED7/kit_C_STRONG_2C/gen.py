"""gen.py OUT VARIANT : PKCDefaultFileManager.cpp as ONE file, built from the landed rows' own function texts; VARIANT says how the functions of the map class are written:
inline = header, `inline`; tmpl = header, class template; plain = ordinary functions in the .cpp, before the manager's; plainend = the same, after; *_noauto = with auto_inline(off) round them"""
import sys,os,re,glob
W=os.environ['W']+'/'; out,v=sys.argv[1:3]
src=lambda a: re.sub(r'(?m)^//.*$','',open(glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read())
def fn(a,sig):
    t=src(a); i=t.index(sig); j=min(t.index('\n}',i)+2,t.index('\n}',i)+2); return t[i:j].replace('PKCTRRedblackNode_00c1ae50','PKCTRRedblackMapNode')
M=[fn('00c1ae20','PKCTRRedblackMap::PKCTRRedblackMap('),fn('00c1ae50','long PKCTRRedblackMap::Find'),fn('00c1a510','long PKCTRRedblackMap::Insert'),fn('00c1b7d0','long PKCTRRedblackMap::Remove'),
   fn('00c1b470','void PKCTRRedblackMap::InsertFixup'),fn('00c1b560','void PKCTRRedblackMap::DeleteFixup'),fn('00c1b200','void PKCTRRedblackMap::RotateLeft'),fn('00c1b250','void PKCTRRedblackMap::RotateRight'),
   'void CMapNodeAllocator::Free(void* node)\n{\n    ::operator delete(node);\n}','void* CMapNodeAllocator::Allocate()\n{\n    return ::operator new(sizeof(PKCTRRedblackMapNode));\n}',
   'void CMapNodeAllocator::Release(PKCTRRedblackMapNode** node)\n{\n    Free(*node);\n    *node = 0;\n}']
M=[m.replace('PAllocator->Release((PKCTRRedblackNode**)&y)','PAllocator->Release(&y)') for m in M]
base=v.split('_')[0]; noauto=v.endswith('_noauto')
CLS=open(W+'rebuild/include/libpk/PKCTRRedblackMap.h').read(); CLS=CLS[:CLS.rindex('#endif')].replace('struct PKCTRRedblackNode; ','//').replace('Release(PKCTRRedblackNode**','Release(PKCTRRedblackMapNode**')
if base=='inline': M=['inline '+m for m in M]
if base=='tmpl':
    CLS=CLS.replace('class CMapNodeAllocator','template<class N> class CMapNodeAllocatorT').replace('class PKCTRRedblackMap {','template<class K> class PKCTRRedblackMapT {').replace('    PKCTRRedblackMap(CMapNode','    PKCTRRedblackMapT(CMapNode').replace('CMapNodeAllocator*','CMapNodeAllocatorT<PKCTRRedblackMapNode>*')
    CLS+='typedef CMapNodeAllocatorT<PKCTRRedblackMapNode> CMapNodeAllocator;\ntypedef PKCTRRedblackMapT<unsigned long> PKCTRRedblackMap;\n'
    q=[]
    for m in M:
        if 'CMapNodeAllocator::' in m: m='template<class N> '+m.replace('CMapNodeAllocator::','CMapNodeAllocatorT<N>::')
        else: m='template<class K> '+m.replace('PKCTRRedblackMap::PKCTRRedblackMap','PKCTRRedblackMapT<K>::PKCTRRedblackMapT').replace('PKCTRRedblackMap::','PKCTRRedblackMapT<K>::')
        q.append(m)
    M=q
B='\n'.join(M)
if noauto: B='#pragma auto_inline(off)\n'+B+'\n#pragma auto_inline(on)\n'
IMP='''extern "C" { __declspec(dllimport) void __stdcall Sleep(unsigned long); __declspec(dllimport) int __stdcall CloseHandle(void*);
__declspec(dllimport) void* __stdcall CreateThread(void*,unsigned long,unsigned long (__stdcall*)(void*),void*,unsigned long,unsigned long*);
__declspec(dllimport) unsigned long __stdcall GetFileSize(void*,unsigned long*); __declspec(dllimport) unsigned long __stdcall SetFilePointer(void*,long,long*,unsigned long);
__declspec(dllimport) int __stdcall ReadFile(void*,void*,unsigned long,unsigned long*,void*); __declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const unsigned short*);
__declspec(dllimport) unsigned long __stdcall GetLastError(); __declspec(dllimport) void* __stdcall CreateFileW(const unsigned short*,unsigned long,unsigned long,void*,unsigned long,unsigned long,void*); }
typedef unsigned short wchar16;
void* __cdecl operator new(unsigned int size);
void __cdecl operator delete(void* block);
'''
DEF=''.join('#define FABLE_RETAIL_%s\n'%d for d in 'CSTRING_BUILDERS CSTRING_ALLOCCOPY CSTRING_DEFAULT_CTOR CSTRING_APPEND_UNSIGNED BANK_LOAD_WRAPPER_PASS23 CSTRING_APPEND_POINTER PKCFILEMANAGER_INLINE_DTOR PKCDEFAULTFILEMANAGER_CTOR PKCDEFAULTFILEMANAGER_VIRTUALS PKCDEFAULTFILEMANAGER_MEMBERS PKCDEFAULTFILEMANAGER_CLOSEFILE PKCTRREDBLACKMAP_REMOVE PKCSTATICQUEUE_PUSH_POP PKCSTATICQUEUE_CTOR_DTOR PKCMAILBOX_TEMPLATE'.split())
MAIL='''template<class T> PKCMailbox<T>::PKCMailbox(PKCQueue<T>* queue, long capacity) : m_lock(), m_pQueue(queue), m_available(0, capacity) { }
template<class T> T PKCMailbox<T>::Receive()
{
    m_available.Wait();
    PKCProtectionInstance lock(&m_lock);
    if (!(m_pQueue->GetCount() > 0)) {
        {
            CString line;
            line << "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCMailbox.h" << "(" << (long)63 << ") : " << "the queue is out of step with the mailbox handler" << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pQueue->Pop();
}
template<class T> long PKCMailbox<T>::Send(const T* item)
{
    PKCProtectionInstance lock(&m_lock);
    if (m_pQueue->IsFull())
        return 1;
    m_available.Release();
    m_pQueue->Push(item);
    return 0;
}
'''
HM=open(W+'rebuild/include/libpk/PKCDefaultFileManager.h').read().replace('#include "libpk/PKCTRRedblackMap.h"',CLS+(B if not base.startswith('plain') else '')+'\n#endif\n//').replace('static unsigned long __stdcall ThreadProc','void AsyncReadThread();\n    static unsigned long __stdcall ThreadProc').replace('FABLE_LIBPK_PKCDEFAULTFILEMANAGER_H','TRIAL_H')
open(os.path.dirname(out)+'/dfm_%s.h'%v,'w').write(HM)
P='PKCDefaultFileManager::'
q=fn('00c1a110','bool PKCDefaultFileManager::QueueRead').replace('request.m_key = key','request.m_pKey = (void*)key').replace('m_size = size','m_a = size')
for x,y in (('m_a = a','m_b = (long)a'),('m_b = b','m_c = (long)b'),('m_c = c','m_d = (long)c'),('m_d = d','m_e = (long)d')): q=q.replace('request.'+x+';','request.'+y+';')
q=q.replace('m_pendingRequests','m_refCount')
th=fn('00c1a9c0','void PKCDefaultFileManager::AsyncReadThread').replace('m_mailbox.Receive(&request);','').replace('SFileRequest request;','SFileRequest request = m_requests.m_mailbox.Receive();').replace('request.m_key','(unsigned long)request.m_pKey').replace('request.m_offset','request.m_a').replace('request.m_size','(unsigned long)request.m_b').replace('request.m_pBuffer','(void*)request.m_c').replace('request.m_context','(void*)request.m_d').replace('request.m_pCallback','((PKCReadCallback*)request.m_e)').replace('CString s(_afxPchNil)','CString s').replace('s.m_pBuffer','s.m_pchData')
FN=[fn('00c19f90','unsigned long '+P+'GetUnitSize'),fn('00c19fa0','void '+P+'ReleaseFileObject'),fn('00c1a070','bool '+P+'GetFileSize').replace('(PKCCriticalSection*)m_section','&m_lock').replace('SOpenFile_00c1a070','SOpenFile'),q,
    fn('00c1a230',P+'~PKCDefaultFileManager'),fn('00c1a370','void '+P+'CloseFile'),fn('00c1a510','bool '+P+'OpenFile'),fn('00c1a870','bool '+P+'ReleaseFile'),th,fn('00c1abb0','CAudioFile* '+P+'Open'),
    fn('00c1ac30','unsigned long __stdcall '+P+'ThreadProc'),fn('00c1ac40',P+'PKCDefaultFileManager(')]
if len(sys.argv)>3: FN=[FN[int(k)] for k in sys.argv[3].split(',')]
open(out,'w').write(DEF+IMP+'#include "libpk/PKCProtectionInstance.h"\n#include "libpk/PKCAutoDelete.h"\n'*0+DEF*0+'#include "libpk/PKCProtectionInstance.h"\n#include "dfm_%s.h"\n#include "engine/CString.h"\n#include "libpk/CDefaultAudioFile.h"\n'%v+MAIL+
 'inline CRequestQueue::CRequestQueue(long capacity) : m_queue(capacity), m_mailbox(&m_queue, capacity) { }\ninline CRequestQueue::~CRequestQueue() { }\nclass PKCReadCallback { public: virtual void OnReadComplete(bool success, void* context); };\n'+
 (B if base=='plain' else '')+'\n'+'\n'.join(FN)+'\n'+(B if base=='plainend' else ''))
