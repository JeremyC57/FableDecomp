import glob
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth2.py').read().split("t=open(K+'src/00ab5fc0")[0])
def put(a,leafname,body,extra=()):
    open(K+f'src/{a}.cpp','w').write('\n'.join(leaf(com(a),leafname)+list(extra))+'\n'+body)
put('009e43b0','??0CJoystick@@QAE@AAVCInputManager@@_N@Z','''#define FABLE_RETAIL_VT_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_TYPED_MEMBERS
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "stlport/fable_containers.h"
#include "engine/CJoystick.h"

CJoystick::CJoystick(CInputManager& manager, bool exclusive)
    : InputManager(manager), NoStoredEvents(0), NoEventScansRunning(0)
{
    ExclusiveMode = exclusive;
}
''')
put('009e4420','??1CJoystick@@UAE@XZ','''#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_VT_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_TYPED_MEMBERS
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "stlport/fable_containers.h"
#include "engine/CJoystick.h"

CJoystick::~CJoystick()
{
}
''')
put('00a3ae70','??0CACompressor@@QAE@PAXJ@Z','''#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CACOMPRESSOR_WORKSPACE_CTOR
#include "engine/CACompressor.h"

namespace {
// Scaffolding, not retail: with one expanded use VC7.1 expands the destructor in the deleting destructor 0x009C6F40 of the class table too, as Fable.exe has it.
void KillOne(CACompressor* compressor) { compressor->CACompressor::~CACompressor(); }
}

CACompressor::CACompressor(void* workspace, long workspace_size)
{
    Workspace = workspace;
    WorkspaceSize = workspace_size;
}
''')
put('00a3aea0','??0CACompressor@@QAE@J@Z','''#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CACompressor.h"

namespace {
// Scaffolding, not retail: with one expanded use VC7.1 expands the destructor in the deleting destructor 0x009C6F40 of the class table too, as Fable.exe has it.
void KillOne(CACompressor* compressor) { compressor->CACompressor::~CACompressor(); }
}

CACompressor::CACompressor(long workspace_size)
{
    OwnWorkspace.resize(workspace_size, 0);
    Workspace = OwnWorkspace.begin();
    WorkspaceSize = workspace_size;
}
''')
h=open('rebuild/include/engine/CACompressor.h').read()
h=h.replace('    CACompressor(long);\n','''    CACompressor(long);
#ifdef FABLE_RETAIL_CACOMPRESSOR_WORKSPACE_CTOR
    CACompressor(void* workspace, long workspace_size);          // 0x00A3AE70 (Ego_r.pdb, FableWin.pdb)
#endif
''',1); open(K+'hdr/CACompressor.h','w').write(h)
put('00ab5320','??1CMouseDX@@UAE@XZ','''#define FABLE_RETAIL_CMOUSE
class CSurface;
#include "engine/CMouseDX.h"
#include "engine/DirectInputDevice8.h"

CMouseDX::~CMouseDX()
{
    if (DMouse) {
        DMouse->Unacquire();
        DMouse->Release();
    }
}
''')
o=open(head('00ab5d00')).read(); b=o[o.rindex('\nCMouseDX::CMouseDX(')+1:].rstrip()+'\n'; m=o[o.index('struct CEngineCursorPrimitive {'):]; m=m[:m.index('GFGetSystemManager();')]; m+='GFGetSystemManager();   // 0x009A4EC0\n'
b=b.replace('InputManagerDX(&manager)','InputManagerDX(manager)')
put('00ab5d00','??0CMouseDX@@QAE@AAVCInputManagerDX@@_N@Z','''#define FABLE_RETAIL_CMOUSE
class CSurface;
#include "engine/CMouseDX.h"
class CInputManager {};
class CInputManagerDX : public CInputManager {};

extern "C" __declspec(dllimport) int __stdcall ShowCursor(int show);   // USER32, IAT 0x01440350

'''+m+'\n'+b)

put('009c6f40','??_GCACompressor@@UAEPAXI@Z','''extern "C" void __cdecl free(void* block);                   // 0x00BFEA14
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#include "engine/CACompressor.h"

namespace {
// Scaffolding, not retail: writes the class table and with it the deleting destructor; one expanded use of the destructor makes VC7.1 expand it there too.
void* CopyOne(const CACompressor& other) { return new CACompressor(other); }
void KillOne(CACompressor* compressor) { compressor->CACompressor::~CACompressor(); }
}
''')
