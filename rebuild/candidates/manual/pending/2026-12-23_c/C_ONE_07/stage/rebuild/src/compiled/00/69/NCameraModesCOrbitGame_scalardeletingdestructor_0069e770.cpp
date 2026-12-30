// Leaf: ??_GCOrbitGame@NCameraModes@@UAEPAXI@Z

#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#include "engine/NCameraModes_CBase.h"
#include "engine/C3DVector.h"
namespace NCameraModes {
class COrbitGame : public CBase {
public:
    virtual void Update();                            // 0x0087C150
    virtual EMode GetModeType() const;                // 0x0069E160
    virtual bool IsShortenOnOcclusion() const;        // 0x0069E170
    virtual bool IsRaiseUpOnHeroNearby() const;       // 0x0069E190
    virtual bool IsFOVChange() const;                 // 0x0069E180
protected:
    virtual void OnInit();                            // 0x0087C070
    virtual void OnDie();                             // 0x0069E1A0
private:
    C3DVector Focus;                                  // +0xa4
    float FocusDistance;                              // +0xb0
    float ZAngle;                                     // +0xb4
    float XAngle;                                     // +0xb8
};
}
// The copy constructor stores the class table, so this file makes the table and its scalar deleting destructor. Not a row.
namespace { NCameraModes::CBase* CopyCOrbitGame(const NCameraModes::COrbitGame& other) { return new NCameraModes::COrbitGame(other); } }
