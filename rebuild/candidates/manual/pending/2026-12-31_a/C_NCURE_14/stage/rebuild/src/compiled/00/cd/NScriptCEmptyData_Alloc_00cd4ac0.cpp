// NScript::CEmptyData::Alloc() -- Allocate an empty master-script data object.
// Leaf: ?Alloc@CEmptyData@NScript@@SIPAVCScriptDataBase@@XZ
// Identity: original NScript class and static fastcall Alloc name in both PDB name sets; own script-info registration 00cda8a3/00cda8dd pairs literal Empty with this data allocator. Own vtable012c2724 has dtor/OnPersist/Init; own base constructor0099a2f0 is original CBaseClassNonCopyable. The propagated animation-util label is wrong.
// Layout: engine/CEmptyData.h. Genuine CBaseClass/CBaseClassNonCopyable/CScriptDataBase hierarchy, original pure OnPersist/Init interface; size4 and no own fields proven by allocation and constructor.
#include <new>
#ifndef _MSC_VER
#define __fastcall
#endif
#include "engine/CBaseClassNonCopyable.h"              // CBaseClassNonCopyable() 0x0099A2F0, ~CBaseClassNonCopyable 0x0099A300
class CPersistContext;
#include "engine/CScriptDataBase.h"
#include "engine/CEmptyData.h"
namespace NScript {
CScriptDataBase* __fastcall CEmptyData::Alloc(){return new CEmptyData;}}