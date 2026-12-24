// MoveAllThingsInVectorToPosition(const vector<CScriptThing>& things, const C3DVector& position) -- take every living script thing in the vector under scripted control and send it to the position
#pragma optimize("y", off)
#pragma optimize("s", on)
// Leaf: ?MoveAllThingsInVectorToPosition@@YIXABV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@ABVC3DVector@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBF679, 99 bytes, `__fastcall` global (vector in ecx, position in edx),
//   plain `ret` (PDB ?MoveAllThingsInVectorToPosition@@YIXABV?$vector@VCScriptThing@@...@@ABVC3DVector@@@Z). No callers
//   in the retail image.
// Label: the catalog name "KillAllThingsInVector" is propagated from 0x00CBED82; this body starts scripting each thing
//   and moves it, and it is the PDB's MoveAllThingsInVectorToPosition (the only CScriptThing-vector global left in
//   the name set with a vector and a C3DVector).
// Callees: CScriptGameResourceObjectScriptedThingBase() @ 0x007E72A0, its MoveToPosition(pos, speed, type, bool, bool)
//   @ 0x007E72F0 (virtual slot 4, called directly on the local), its destructor @ 0x007E74D0; CScriptThing slot 75
//   IsAlive (+0x12c); CGameScriptInterface (global @ 0x0143E8F8) slot 8 StartScriptingEntity (+0x20, 0x0089B5B0) with
//   priority 4.
// Shape: frame-pointer size TU; one resource-object local for the whole loop (built before begin is read, destroyed
//   after it), begin read once into esi, end re-read every pass, the position kept in ebx; the speed is the float 0
//   (`fldz ; push ecx ; fstp [esp]`), the move type 0, the flags false / true.
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
namespace std {
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector {
public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    const T* begin() const { return _M_start; }
    const T* end() const { return _M_finish; }
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
};
}
enum EScriptEntityMoveType { MOVE_TYPE_WALK = 0 };
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_4 = 4 };
class CScriptGameResourceObjectScriptedThingBase {      // 0x10 bytes, vtable 0x0127094C
public:
    CScriptGameResourceObjectScriptedThingBase();       // 0x007E72A0
    virtual ~CScriptGameResourceObjectScriptedThingBase();      // 0x007E74D0
    virtual void MoveToPosition(const C3DVector& position, float speed, EScriptEntityMoveType type, bool a, bool b);   // 0x007E72F0 (header slot 4; direct call on the local)
    unsigned char _body[0xc];                           // + the vptr = 0x10 bytes
};
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)

void __fastcall MoveAllThingsInVectorToPosition(const std::vector<CScriptThing>& things, const C3DVector& position)
{
    CScriptGameResourceObjectScriptedThingBase object;
    for (const CScriptThing* it = things.begin(); it != things.end(); ++it) {
        if (it->IsAlive()) {
            pDSTGame->StartScriptingEntity(*it, object, SCRIPT_AI_PRIORITY_4);
            object.MoveToPosition(position, 0.0f, MOVE_TYPE_WALK, false, true);
        }
    }
}