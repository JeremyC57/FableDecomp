// NScript::Cjoss_test_scriptsData::Alloc() -- Allocate an empty master-script data object.
// Leaf: ?Alloc@Cjoss_test_scriptsData@NScript@@SIPAVCScriptDataBase@@XZ
// Identity: original NScript class and static fastcall Alloc name in both PDB name sets; own script-info registration 00cda705/00cda73f pairs literal joss_test_scripts with this data allocator. Own vtable012c2730 has dtor/OnPersist/Init; own base constructor0099a2f0 is original CBaseClassNonCopyable. The propagated animation-util label is wrong.
// Layout: engine/Cjoss_test_scriptsData.h. Genuine CBaseClass/CBaseClassNonCopyable/CScriptDataBase hierarchy, original pure OnPersist/Init interface; size4 and no own fields proven by allocation and constructor.
#include <new>
#ifndef _MSC_VER
#define __fastcall
#endif
#include "engine/CBaseClassNonCopyable.h"              // CBaseClassNonCopyable() 0x0099A2F0, ~CBaseClassNonCopyable 0x0099A300
class CPersistContext;
#include "engine/CScriptDataBase.h"
#include "engine/Cjoss_test_scriptsData.h"
namespace NScript {
CScriptDataBase* __fastcall Cjoss_test_scriptsData::Alloc(){return new Cjoss_test_scriptsData;}}