// CWorld::EAMoveCreature(const CGameEvent*) -- game-event action: unpack a creature UID, a 2D movement vector and the game action from the event and apply the relative movement acceleration to that creature if it still exists and is alive
// Leaf: ?EAMoveCreature@CWorld@@QAEXPBVCGameEvent@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Flags: /GS
// Retail: Fable.exe @ 0x006295C0, 225 bytes (/GS cookie 0x0139C8A8). PDB ?EAMoveCreature@CWorld@@QAEXPBVCGameEvent@@@Z
// Callees: CWorld::GetPlayer(long) 0x0049D850 (manifest "_Cons_val<...>"; result unused), CGameEvent::GetData
// 0x009F17A0 (label "CEventPacket::CopyToBuffer"), CMemoryBuffer::Read(unsigned long, void*) 0x009F18F0 (label
// "CircularBuffer_Read"), CWorld virtual slot 3 GetThingManager (vtable 0x012390F0 -> 0x0049E1B0),
// CThingManager::GetThingWithUID(__int64) 0x0051ED80 (label "CStopWatch::GetTicks"),
// CThingPlayerCreature::ApplyRelativeMovementAcceleration(const C3DVector&, EGameAction) 0x006AD3C0,
// __security_check_cookie 0x00BFE9F9.
// Shape: the payload (8-byte UID, X, Y, action) is read field by field through the event's 44-byte CMemoryBuffer
// (inline ctor zeroes +0x20/+0x24/+0x28); X lands in the dead `event` argument slot. The movement vector (X, Y, 0) is a
// named C3DVector built before the thing lookup; the 64-bit UID is pushed before the virtual GetThingManager() call.
// CThing Dead is +0x91 bit 0 (retail).
// NF95 2026-11-19 (q11320): the unpacking buffer is Ego_r.pdb CGameEventDataPackage (engine/CGameEventDataPackage.h layout, 0x2C bytes)
//   read through ?GetData@CGameEventDataPackage@@QAEXJPAX@Z 0x009F18F0 (Ego_r.pdb 0x00B454F0 / FableWin.pdb 0x030A2200) and filled by
//   ?GetDataPackage@CGameEvent@@QBEXPAVCGameEventDataPackage@@@Z 0x009F17A0 (Ego_r.pdb 0x00B453F0); were the stand-ins
//   CMemoryBuffer::Read(unsigned long, void*) and CGameEvent::GetData(CMemoryBuffer&).
// NF97 2026-11-19 (port): the read buffer is the shared engine/CGameEventDataPackage.h class (FABLE_RETAIL_CGAMEEVENTDATAPACKAGE:
//   inline ctor zeroing Length / StartPos / EndPos, GetData 0x009F18F0), no longer a local model.
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CThingManager.h"
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#include "engine/CGameEventDataPackage.h"
class CGameEvent { public:
    long          Type;                            // +0x00
    signed char   Player;                          // +0x04
    unsigned char Data[32];                        // +0x05
    unsigned char EndPos;                          // +0x25
    bool          Valid;                           // +0x26
    bool          Replacement;                     // +0x27
    void GetDataPackage(CGameEventDataPackage* package) const;     // 0x009F17A0
};

#include "engine/C3DVector.h"
enum EGameAction { GAME_ACTION_NONE = 0 };

class CThingPlayerCreature { public:
    unsigned char _pad[0x91];
    unsigned char Dead : 1;                        // +0x91 bit 0
    void ApplyRelativeMovementAcceleration(const C3DVector& acceleration, EGameAction action);   // 0x006AD3C0
};

class CPlayer;

class CWorld { public:
    virtual void _slot0();
    virtual void _slot1();
    virtual void _slot2();
    virtual CThingManager* GetThingManager();      // slot 3 (0x0049E1B0)
protected:
    CPlayer* GetPlayer(unsigned long number);               // 0x0049D850 ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z (Ego_r/FableWin, protected)
public:
    void EAMoveCreature(const CGameEvent* event);
};

void CWorld::EAMoveCreature(const CGameEvent* event)
{
    CPlayer* player = GetPlayer(event->Player);
    CGameEventDataPackage buffer;
    event->GetDataPackage(&buffer);
    __int64 uid;
    buffer.GetData(8, &uid);
    float x;
    buffer.GetData(4, &x);
    float y;
    buffer.GetData(4, &y);
    EGameAction action;
    buffer.GetData(4, &action);
    C3DVector acceleration(x, y, 0.0f);
    CThingPlayerCreature* creature = reinterpret_cast<CThingPlayerCreature*>(reinterpret_cast<CThingManager*>((GetThingManager()))->CThingManager::GetPThingWithUID((unsigned __int64)(uid)));
    if (creature && !creature->Dead)
        creature->ApplyRelativeMovementAcceleration(acceleration, action);
}