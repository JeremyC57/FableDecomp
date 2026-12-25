exec(open(__import__('os').environ['L']+'/v12/pk1/w.py').read())
p=D+'inc/engine/CSalBuffer.h'; s=open(p).read()
if 'virtual void Release();                        // slot 1' not in s:
    s=s.replace('''    ~CCodaRefCounter();
    bool IncRefCount();''','''    ~CCodaRefCounter();
#ifdef FABLE_RETAIL_CSALBUFFER_METHODS
    virtual void Release();                        // slot 1 of the class table 0x012B5860: 0x00C3C5B0, empty; CSalBufferBase and CSalBuffer override it
#endif
    bool IncRefCount();''',1); open(p,'w').write(s)
sw='''#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"
'''
w('00c3c5b0','''// CCodaRefCounter::Release() -- empty; slot 1 of the class table 0x012B5860.
// Leaf: ?Release@CCodaRefCounter@@UAEXXZ
'''+nm('00c3c5b0')+'''// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C5B0, 1 byte.
// Name: the derived classes CSalBufferBase and CSalBuffer (GameCODA SDK 2.10 names) have their Release (0x00C3C450, 0x00C3C720) in this slot, so the function
//   that they override has that name. SDK 2.10 itself has no table for CCodaRefCounter (see engine/CSalBuffer.h).
'''+sw+'''
void CCodaRefCounter::Release()
{
}
''')
w('00c2a270',''+re.sub(r'(?s)struct CAsyncThreadLauncher \{.*?\};\n','#define FABLE_RETAIL_PKCTHREAD_CONSTRUCTORS\n#include "libpk/DinkumwareVector.h"\n#include "libpk/PKCThread.h"\n',open(path('00c2a270')).read()).replace('CAsyncThreadLauncher::StartThread','PKCThread::StartThread').replace('ThreadHandle = ','m_hThread = ').replace('StackSize, AsyncThreadProc','m_stackSize, AsyncThreadProc'))
print(open(D+'src/00c2a270.cpp').read())
