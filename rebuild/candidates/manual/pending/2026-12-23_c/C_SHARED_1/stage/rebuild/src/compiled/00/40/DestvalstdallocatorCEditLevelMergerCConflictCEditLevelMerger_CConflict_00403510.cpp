// CSystemManagerInit::~CSystemManagerInit() -- the implicit destructor: six strings, last member first
// Leaf: ??1CSystemManagerInit@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00403510, 61 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb (main.obj); compiler-generated there. The strings are TempPath +0xBC, LogfileName +0xB8, the string of
//    DisplayManagerInit at +0x94, StreamingFontBankHandle +0x30, FontBankHandle +0x2C and AppName +0x0C.
// Callees: CWideString::~CWideString 0x0099B510 (four), CCharString::~CCharString 0x0099EAE0 (two).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYSTEMMANAGER
#include "engine/CSystemManagerInit.h"
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the implicit destructor.
void DestroyInit(CSystemManagerInit* object) { object->CSystemManagerInit::~CSystemManagerInit(); }
}
