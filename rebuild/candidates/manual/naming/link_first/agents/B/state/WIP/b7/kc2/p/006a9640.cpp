// CThingPlayerCreature::GetCurrentRelativeMovementAngleXY() -- the XY angle of the display engine's camera transform when its override flag is set, else the camera object's own angle
// Retail: Fable.exe 0x006A9640, 65 bytes.
// Leaf: ?GetCurrentRelativeMovementAngleXY@CThingPlayerCreature@@QBEMXZ
// Callees: CThing::PeekWorld 0x004C7AB0, 0x0049D9D0 (engine state record: flag byte at +0x220), display-engine
// vtable slot 6 (+0x18, returns a 0x38-byte transform by hidden pointer), the transform's XY angle
// 0x00A0C380 (fpatan of +0x18/+0x1c), slot 7 (+0x1c) of the engine's camera at +0x34 (float result).
// Shape: the engine in a local (esi); the transform is a by-value temporary in the 0x38-byte frame whose
// angle member is called on the returned pointer; both float results return from the call (no tail jump:
// the frame must be released).
struct CTransform {
    unsigned char _data[0x38];
    float GetAngleXY() const;                            // 0x00A0C380
};

struct CEngineState {
    unsigned char _pad00[0x220];
    bool          m_useTransform;                        // +0x220
};

class CCamera { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006();
    virtual float GetAngleXY();                          // slot 7 (+0x1c)
};

class CPlayer;
class CWorld { public:
    CPlayer const* PeekMyPlayer() const;   // 0x0049D9D0 (Ego_r.pdb ?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ)
};
class CDisplayEngine { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005();
    virtual CTransform GetCameraTransform();             // slot 6 (+0x18)
    unsigned char _pad04[0x30];
    CCamera*      m_pCamera;                             // +0x34
};

#include "engine/CThing.h"
class CThingPlayerCreature : public CThing { public:
    float GetCurrentRelativeMovementAngleXY() const;
};

float CThingPlayerCreature::GetCurrentRelativeMovementAngleXY() const
{
    CDisplayEngine* engine = (CDisplayEngine*)&PeekWorld();   // 0x004C7AB0; the world through its CIDrawWorld slots
    if (((CEngineState*)((CWorld*)engine)->PeekMyPlayer())->m_useTransform)
        return engine->GetCameraTransform().GetAngleXY();
    return engine->m_pCamera->GetAngleXY();
}