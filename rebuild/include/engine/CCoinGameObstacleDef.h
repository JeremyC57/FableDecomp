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
#ifdef FABLE_RETAIL_CCOINGAMEOBSTACLEDEF_IMPLICIT_MEMBERS
    // Opt-in (agent DEF5, 2026-12-06, row 0x004D8F0B CCoinGameObstacleDef::Alloc): R1 (owner 2026-12-06), retail's special members. Ego_r.pdb and FableWin.pdb
    // type records mark all of CCoinGameObstacleDef's special members compiler-generated (default ctor, copy ctor, virtual dtor, operator=), so retail's
    // class declares none: the implicit default ctor is what retail's Alloc inlines (base ctor call + vftable store) and what VC7.1 emits as
    // ??0CCoinGameObstacleDef@@QAE@XZ (the retail out-of-line copy 0x004D5969, a landed row). The #else lines are the header's earlier declarations.
#else
    CCoinGameObstacleDef();
    virtual ~CCoinGameObstacleDef();
#endif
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
