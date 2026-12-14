#ifndef FABLE_ENGINE_CPLAYERDEF_H
#define FABLE_ENGINE_CPLAYERDEF_H
#ifdef FABLE_RETAIL_PLAYER_DEF_COPY_PASS33
#include "engine/CParentDefClassBase.h"
#include "engine/CRGBColour.h"

// Ego_r CPlayerDef members follow the retail packed parent at 0x3c.
class CPlayerDef : public CParentDefClassBase {
public:
    virtual void Copy(const CDefClassBase*);
    virtual void Transfer(CPersistContext&);
    virtual unsigned long GetSizeofClass();
    long CharacterDef;
    CRGBColour Colour;
};
FABLE_STATIC_ASSERT(sizeof(CPlayerDef)==0x44);
#endif
#endif
