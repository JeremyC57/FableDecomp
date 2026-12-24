// CTCDegradableBarrier::CTCDegradableBarrier(CThing& thing) -- construct the base CTCDegradableBase with the parent thing, then store this class's table
// Leaf: ??0CTCDegradableBarrier@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007710D0, 25 bytes, thiscall, `ret 4`, returns this.
// Retail bytes: push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCDegradableBase::CTCDegradableBase ; mov dword ptr [esi],offset CTCDegradableBarrier::`vftable' ; mov eax,esi ; pop esi ; ret 4
// Name: Ego_r.pdb 0x0077EB60 and FableWin.pdb 0x026176F0.
// Callee: CTCDegradableBase::CTCDegradableBase(CThing&) 0x008EC850 (protected).
// Class: no engine header defines CTCDegradableBarrier; it is a class over its direct RTTI base engine/CTCDegradableBase.h, as in the landed 0x00771100. The base's own
//   virtual functions and GetClassTypeName fill the 31 slots of the class table 0x0126A6A4. The destructor is the compiler's own: the deleting destructor 0x00771120
//   calls CTCDegradableBase::~CTCDegradableBase 0x007710A0 directly.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
class C3DVector;
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT                 // the three hit handlers of the base
#define FABLE_RETAIL_CTCDEGRADABLEBASE_GETINTERFACETYPE_DECL
#define FABLE_RETAIL_CTCDEGRADABLEBASE_CTOR
#include "engine/CTCDegradableBase.h"

class CTCDegradableBarrier : public CTCDegradableBase
{
public:
    CTCDegradableBarrier(CThing& thing);
    virtual CCharString GetClassTypeName() const;                        // slot 22 0x00771100
};

CTCDegradableBarrier::CTCDegradableBarrier(CThing& thing)
    : CTCDegradableBase(thing)
{
}
