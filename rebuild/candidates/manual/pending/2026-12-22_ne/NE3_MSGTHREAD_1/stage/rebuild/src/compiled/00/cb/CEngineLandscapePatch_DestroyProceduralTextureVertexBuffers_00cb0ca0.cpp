// CGenericList<CMsg>::~CGenericList() -- compiler-generated: jump to ~CBaseList
// Leaf: ??1?$CGenericList@VCMsg@@@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB0CA0, 5 bytes: jmp to CBaseList::~CBaseList 0x00CB1890.
// Identity: the destructor of CMsgThread::m_ThreadQueue (wxutil.h, wxlist.h: the class template adds nothing to CBaseList). Its only reference is the
//   unwind funclet 0x012173A0 of ~CMsgThread 0x00CB0F10, which destroys the member at +0x0c; the destructor itself has the body expanded.
// Thin row: the unit of ~CMsgThread emits it. Included below with no code of its own.
#include "../src/compiled/00/cb/unattributed_CAudioWorker00cb0f10dtor_00cb0f10.cpp"
