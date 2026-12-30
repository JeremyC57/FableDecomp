#ifndef FABLE_ENGINE_CTCSOUNDATMOSPHERE_H
#define FABLE_ENGINE_CTCSOUNDATMOSPHERE_H
// CTCSoundAtmosphere and CTCSoundAtmosphereVillage: members, access and order from the class records of all three PDBs; class tables 0x01271DFC and
// 0x0124111C of Fable.exe. The destructors, copy constructors and assignments are the compiler's own in the PDBs, so none is declared.
#include <stddef.h>
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
class CSoundAtmospheresDef;
class CTCSoundAtmosphere : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_SOUND_ATMOSPHERE; }
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21 0x004DCE6F
    CTCSoundAtmosphere(CThing& thing);                                   // 0x007F5370
    virtual void OnInitialActivate();                                    // slot 6 0x007F53A0
    virtual bool HasFrameUpdate() const;                                 // slot 8 0x004DCE75
    virtual void FrameUpdate();                                          // slot 9 0x007F53B0
    virtual float GetGain(const CCharString& name) = 0;                  // slot 28
protected:
    float TimeUntilNextUpdate;                                           // +0x0C
private:
    CDefPointer<const CSoundAtmospheresDef> PDef;                        // +0x10
};
FABLE_STATIC_ASSERT(sizeof(CTCSoundAtmosphere) == 0x14);

class CTCSoundAtmosphereVillage : public CTCSoundAtmosphere {
public:
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                 // 0x004DF1CC
    static CCharString FABLE_FASTCALL StatGetClassTypeName();            // 0x004D6122
    virtual CCharString GetClassTypeName() const;                        // slot 22 0x004DCE78
    CTCSoundAtmosphereVillage(CThing& thing) : CTCSoundAtmosphere(thing) { }   // 0x004DCE57
    virtual void OnInitialActivate();                                    // slot 6 0x007F50B0
    virtual float GetGain(const CCharString& name);                      // slot 28 0x007F5150
private:
    long NumLivingSpaces;                                                // +0x14
    long NumVillageMembers;                                              // +0x18
};
FABLE_STATIC_ASSERT(sizeof(CTCSoundAtmosphereVillage) == 0x1C);
#endif
