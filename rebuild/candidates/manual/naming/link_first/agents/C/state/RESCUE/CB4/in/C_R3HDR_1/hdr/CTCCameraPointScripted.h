#ifndef FABLE_ENGINE_CTCCAMERAPOINTSCRIPTED_H
#define FABLE_ENGINE_CTCCAMERAPOINTSCRIPTED_H
// CTCCameraPointScripted : CTCCameraPointDefinitionBase (Ego_r.pdb struct_layouts_egor.tsv, 136 bytes, RTTI base CTCCameraPointDefinitionBase).
// Members: Ego_r.pdb. Virtual functions: Ego_r.pdb / FableWin.pdb, in the slots of Fable.exe's class table 0x01269C84. The PDBs also list
// SetHeightDeltaZ, SetLeafDataInWindow and GetLeafDataFromWindow; Fable.exe's table keeps the base functions in slots 31 and 32, so the
// class does not declare them here. The deleting destructor 0x0075F290 (slot 0) is implicit.
// Needs FABLE_RETAIL_CTCBASE, FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE and FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CTOR.
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointGeneralCase.h"
class CTCCameraPointScripted : public CTCCameraPointDefinitionBase {
public:
    enum EEditorPointAcquisionType { };                                  // the enumerators are in no name set
    CTCCameraPointScripted(CThing&);                                     // 0x0075CC60
    virtual bool HasFrameUpdate() const;                                 //  8 0x0075EE10
    virtual bool Validate(CCharString&) const;                           // 17 0x0075CDF0
    virtual CCharString GetClassTypeName() const;                        // 22 0x0075EDD0
    virtual ECameraPointType GetCameraPointType() const;                 // 28 0x0075EDF0
    virtual bool IsLeafCriteriaMet();                                    // 29 0x0075EE00
    virtual void OnSerialseLeaf(CPersistContext&);                       // 33 0x0075D320
private:
    C3DVector StartPos;                                                  // +0x40
    C3DVector EndPos;                                                    // +0x4c
    C3DVector LookPos;                                                   // +0x58
    C3DVector LookPosEnd;                                                // +0x64
    unsigned __int64 ThingUID;                                           // +0x70
    EEditorPointAcquisionType PAT;                                       // +0x78
    float TransitionTime;                                                // +0x7c
    bool LookDirSet;                                                     // +0x80
    bool StartPosSet;                                                    // +0x81
    bool EndPosSet;                                                      // +0x82
};
FABLE_STATIC_ASSERT(sizeof(CTCCameraPointScripted) == 0x88);
#endif
