// Contract default (HP8 header health, 2026-11-29): the branch FABLE_RETAIL_CCOINGAMEOBSTACLEDEF_PASS26 + FABLE_RETAIL_DEF_CLASS_BASE needs FABLE_RETAIL_CCHARSTRING; its
// 1 landed includers supply them first (no includer's preprocessed text changes), so the header compiles alone
// (gen_port probe rows 0x004DEC1C).
#if defined(FABLE_RETAIL_CCOINGAMEOBSTACLEDEF_PASS26) && defined(FABLE_RETAIL_DEF_CLASS_BASE)
#ifndef FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING
#endif
#endif
#ifndef FABLE_ENGINE_CCOINGAMEOBSTACLEDEF_H
#define FABLE_ENGINE_CCOINGAMEOBSTACLEDEF_H
#ifdef FABLE_RETAIL_CCOINGAMEOBSTACLEDEF_PASS26
#include "engine/CSubDefClassBase.h"
#include "fable_string.h"

// Ego_d TPI 0x339BB: public CSubDefClassBase and Radius at 0x28, full size 0x2C.
// Retail allocation, Copy, GetSizeofClass and the FindObstacles radius read corroborate the layout.
class CCoinGameObstacleDef : public CSubDefClassBase {
public:
    CCoinGameObstacleDef();
    virtual ~CCoinGameObstacleDef();
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext&);
    static CDefClassBase* FABLE_FASTCALL Alloc();
    static CCharString FABLE_FASTCALL StatGetTypeName() { return "CCoinGameObstacleDef"; }
    float Radius;
};
FABLE_STATIC_ASSERT_AT(21, sizeof(CCoinGameObstacleDef) == 0x2C);
FABLE_STATIC_ASSERT_AT(22, offsetof(CCoinGameObstacleDef, Radius) == 0x28);
#endif
#endif
