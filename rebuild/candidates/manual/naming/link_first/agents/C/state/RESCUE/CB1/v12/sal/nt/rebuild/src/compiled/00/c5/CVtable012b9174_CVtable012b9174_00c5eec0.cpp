// CSalOutputNull::CSalOutputNull() -- the class table 0x012B9174, no frames ready
// Leaf: ??0CSalOutputNull@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5EEC0, oracle length 19 bytes.
// Retail bytes:  mov eax,ecx ; mov dword ptr [eax],offset vftable ; mov dword ptr [eax+604h],0 ; ret
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputNull.obj); CSalPlatform::CreateSw 0x00C3F9D0 builds the class with it.
// Naming (kit C_PKTABLES_4): the self was ??0CVtable_012b9174@@QAE@XZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY   // the deleting destructor of the base that this object writes is then retail's form (0x00C572D0)
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

CSalOutputNull::CSalOutputNull()
{
    m_readyCount = 0;
}
