#ifndef FABLE_ENGINE_CTCOBSTACLE_H
#define FABLE_ENGINE_CTCOBSTACLE_H
// CTCObstacle : CTCBase, 0x14 bytes, class table 0x0123E28C (RTTI .?AVCTCObstacle@@). Members and their offsets: Ego_r.pdb. Functions: Ego_r.pdb and FableWin.pdb; which of
// them are virtual, their order and access: FableWin.pdb class record. The retail addresses are read from the class table.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
class CSteeringAgent;
class CObstacleNavigatorExternalInterface;
class CTCObstacle : public CTCBase {
public:
    CTCObstacle(CThing& thing);                                          // 0x004D63FB
    virtual ~CTCObstacle();                                              // 0x004D95EB
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21, 0x004D6417
    virtual CCharString GetClassTypeName() const;                        // slot 22, 0x004D641D
    virtual void OnInitialActivate();                                    // slot 6, 0x004DF365
    virtual void OnKill();                                               // slot 14, 0x004D959D
private:
    CSteeringAgent*                      SteeringAgent;                  // +0x0c
    CObstacleNavigatorExternalInterface* PInterface;                     // +0x10
};
FABLE_STATIC_ASSERT(sizeof(CTCObstacle) == 0x14);
#endif
