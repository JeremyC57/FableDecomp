"""mkhdr.py : trial, 00c1a370 on the shared map and manager headers with two new switches"""
import os,subprocess
W=os.environ['W']; K=os.environ['L']+'/kit_C_STRONG_1/'; X=K+'hdrtrial/'; D='rebuild/src/compiled/00/c1/PKCDefaultFileManager_CloseFile_00c1a370.cpp'
g=lambda p:subprocess.check_output(['git','show','HEAD:'+p],cwd=W,text=True)
def rep(s,a,b): assert s.count(a)==1,(s.count(a),a); return s.replace(a,b)
p='rebuild/include/libpk/PKCTRRedblackMap.h'; h=g(p)
h=rep(h,'class CMapNodeAllocator {  ','''#ifdef FABLE_RETAIL_PKCTRREDBLACKMAP_REMOVE
struct PKCTRRedblackNode;                                  // the node type in the landed name of Release
#endif
class CMapNodeAllocator {  ''')
h=rep(h,'''// slot 1: 0x00C1B330, one node
''','''// slot 1: 0x00C1B330, one node
#ifdef FABLE_RETAIL_PKCTRREDBLACKMAP_REMOVE
    void Release(PKCTRRedblackNode** node);                // 0x00C1B1E0: frees the node and clears the pointer
#endif
''')
h=rep(h,'''    CMapNodeAllocator* PAllocator;  ''','''#ifdef FABLE_RETAIL_PKCTRREDBLACKMAP_REMOVE
    // Opt-in (row 0x00C1A370): looking up and removing.
    long Find(const unsigned long* key, void** value);     // 0x00C1AE50: 0 found, 3 not there
    long Remove(const unsigned long* key);                 // 0x00C1B7D0: 0 done, 3 not there
    void DeleteFixup(PKCTRRedblackMapNode* x);             // 0x00C1B560
#endif
    CMapNodeAllocator* PAllocator;  '''); open(X+p,'w').write(h)
p='rebuild/include/libpk/PKCDefaultFileManager.h'; h=g(p)
h=rep(h,'''    bool ReleaseFile(unsigned long key); //''','''#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE
    void CloseFile(unsigned long key);               // 0x00C1A370
#endif
    bool ReleaseFile(unsigned long key); //'''); open(X+p,'w').write(h)
s=open(K+'st/'+D).read()
s=rep(s,'#include "libpk/PKCProtectionInstance.h"\n','''#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23        // PKCFileManager, the manager's base class
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE
#define FABLE_RETAIL_PKCTRREDBLACKMAP_REMOVE
#include "libpk/PKCDefaultFileManager.h"
#include "libpk/PKCProtectionInstance.h"
''')
i=s.index('class CString { public:'); j=s.index('struct SOpenFile {'); s=s[:i]+s[j:]   # CString, CDebugBreak, _afxPchNil and the hook are those of engine/CString.h
s=rep(s,'#define FABLE_RETAIL_BANK_LOAD','#define FABLE_RETAIL_CSTRING_BUILDERS\n#define FABLE_RETAIL_CSTRING_ALLOCCOPY\n#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR\n#include "engine/CString.h"\n#define FABLE_RETAIL_BANK_LOAD')
s=s.replace('CString s(_afxPchNil);','CString s;').replace('s.m_pBuffer','s.m_pchData').replace('<< 65 <<','<< 65L <<').replace('<< 68 <<','<< 68L <<')
i=s.index('struct SOpenFile {'); j=s.index('#pragma auto_inline(off)'); s=s[:i]+s[j:]
i=s.index('struct PKCDefaultFileManager {'); j=s.index('void PKCDefaultFileManager::CloseFile('); s=s[:i]+s[j:]
s=rep(s,'PKCProtectionInstance lock((PKCCriticalSection*)m_section);','PKCProtectionInstance lock(&m_lock);'); open(X+D,'w').write(s)
