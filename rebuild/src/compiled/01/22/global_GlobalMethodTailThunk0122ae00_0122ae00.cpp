// The atexit destructor thunk of the static libpk CString at 0x0143BB3C (initializer 0x01224B60): ~CString 0x00C0BA40
// Leaf: ?GlobalMethodTailThunk_0122ae00@@YIXXZ
// ??1CString@@QAE@XZ (name-fix NF38; was AutoTinyThunkTarget::Invoke_00c0ba40 on a stand-in object). wfn4 IDENT-BAKED: the object's
//   descriptive name g_EmptyCString replaces the address placeholder g_CString_0143bb3c (see 0x01224B60).
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "engine/CString.h"
extern CString g_EmptyCString;                  // 0x0143BB3C
void __fastcall GlobalMethodTailThunk_0122ae00()
{
    g_EmptyCString.CString::~CString();
}
