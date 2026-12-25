exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
def hd(n,reps):
    p=K+'hdr/'+n; h=open('rebuild/include/engine/'+n).read()
    for a,b in reps: assert h.count(a)==1,(n,a); h=h.replace(a,b)
    open(p,'w').write(h)
hd('CSuspendableProcessMicrothread.h',[
('struct MicroThreadInfo;\n','''#ifdef FABLE_RETAIL_MICROTHREAD_NAMESPACE
// Opt-in (rows 0x00A44740, 0x00A44620, 0x00A447D0): MicroThreadInfo is a class of the namespace MicroThread and the two functions stand beside it,
// as in Ego_r.pdb and FableWin.pdb. Declarations only.
namespace MicroThread {
    class MicroThreadInfo;
    MicroThreadInfo* FABLE_FASTCALL CreateMicroThread(void (* const entry)(void*), void* const argument);   // 0x009D8710
    void FABLE_FASTCALL DeleteMicroThread(MicroThreadInfo* thread);      // 0x009D8640
}
using MicroThread::MicroThreadInfo;
#else
struct MicroThreadInfo;
#endif
'''),
])
M='''#ifdef _MSC_VER
#pragma optimize("", off)
#endif
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR_DECL
#define FABLE_RETAIL_MICROTHREAD_NAMESPACE
#include "engine/CSuspendableProcessMicrothread.h"
#include "engine/CGenericException.h"

'''
M2=M.replace('#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR_DECL\n','').replace('#include "engine/CGenericException.h"\n','')
C='extern long g_NumMicrothreads;                                           // 0x013D283C\n\n'
put('00a44740','??0CSuspendableProcessMicrothread@@IAE@_NJM@Z',M+C+'''CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool terminate_using_exceptions, long stack_size, float timeslice_length)
    : CASuspendableProcess(terminate_using_exceptions, stack_size, timeslice_length)
{
    PMicrothread = 0;
    PMicrothread = MicroThread::CreateMicroThread(ThreadEntry, this);
    if (PMicrothread == 0)
        throw CGenericException("Failed to create fibre");
    g_NumMicrothreads = g_NumMicrothreads + 1;
}
''')
put('00a44620','??1CSuspendableProcessMicrothread@@MAE@XZ',M2+C+'''CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread()
{
    TerminateProcess();
    MicroThread::DeleteMicroThread(PMicrothread);
    --g_NumMicrothreads;
}
''')
put('00a447d0','?Restart@CSuspendableProcessMicrothread@@UAEXXZ',M+'''void CSuspendableProcessMicrothread::Restart()
{
    if (PMicrothread)
        MicroThread::DeleteMicroThread(PMicrothread);
    PMicrothread = MicroThread::CreateMicroThread(ThreadEntry, this);
    StopRunning = false;
    if (PMicrothread == 0)
        throw CGenericException("Failed to create Microthread");
}
''')
put('00a44a40','??_GCSuspendableProcessMicrothread@@MAEPAXI@Z','#include "../src/compiled/00/a4/CSuspendableProcessMicrothread_CSuspendableProcessMicrothread_00a44740.cpp"\n')
LL='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELLOADER_SUSPENDABLEPROCESS
#define FABLE_RETAIL_CLEVELLOADER_CTOR
#include "fable_string.h"
#include "engine/CLevelLoader.h"
template <> std::list<CCountedPointer<CLevelLoader::CObject> >::~list();   // 0x006C2D20

CLevelLoader::CLevelLoader(CThingManager& thing_manager, CWorldMap& world_map, CWorld& world)
    : CSuspendableProcessMicrothread(false, 64000, 0.1f)
    , ThingManager(&thing_manager)
    , WorldMap(&world_map)
    , World(&world)
{
}
'''
put('006c26b0','??0CLevelLoader@@QAE@AAVCThingManager@@AAVCWorldMap@@AAVCWorld@@@Z',LL)
put('006c2e90','??_GCLevelLoader@@UAEPAXI@Z','#include "../src/compiled/00/6c/CLevelLoader_CLevelLoader_006c26b0.cpp"\n')
open(K+'src/009d8640.cpp','w').write('''// MicroThread::DeleteMicroThread: deletes a micro thread through its virtual destructor (slot 2); a null pointer is allowed.
// Leaf: ?DeleteMicroThread@MicroThread@@YIXPAVMicroThreadInfo@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D8640, length 12 bytes (+ int3 padding).
// Evidence: Ego_r.pdb 0x00B2B970 and FableWin.pdb 0x02F6C9B0; the callers are ~CSuspendableProcessMicrothread 0x00A44620 and Restart 0x00A447D0.
#define FABLE_FASTCALL __fastcall
namespace MicroThread {
    class MicroThreadInfo {
    public:
        virtual void MarkAsDead();                          // slot 0
        virtual unsigned int MicroThreadStackSize() const = 0;   // slot 1
        virtual ~MicroThreadInfo();                         // slot 2
    };

    void FABLE_FASTCALL DeleteMicroThread(MicroThreadInfo* thread)
    {
        delete thread;
    }
}
''')
