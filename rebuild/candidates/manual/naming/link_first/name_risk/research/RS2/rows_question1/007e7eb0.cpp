// CTCFireheartMinigame::`scalar deleting destructor'(unsigned int flags) -- ~CTCFireheartMinigame, then operator delete when bit 0 of flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7EB0, `ret 4`; vftable 0x012709CC slot 0; calls 0x007E7ED0 (the class destructor) and operator delete 0x00BFE9BC.
// Naming (NF456, r454b unit with 0x007E7ED0): the destructor call is the real one, ??1CTCFireheartMinigame@@UAE@XZ (Ego_r + FableWin name sets; virtual),
//   written as the qualified call `minigame->CTCFireheartMinigame::~CTCFireheartMinigame()` (direct, not through the vftable); was the free stand-in
//   CTCFireheartMinigame_dtor. The self stays the free stand-in: retail's ??_GCTCFireheartMinigame@@UAEPAXI@Z (Ego_r name set) is compiler-generated
//   and only emitted beside the vftable (the ctor-owned thin-row route), which is not this row's object.
// Leaf: ??_GCTCFireheartMinigame@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCFireheartMinigame_scalar_deleting_destructor@@YIPAXPAVCTCFireheartMinigame@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CTCFireheartMinigame : public CTCBase {
public:
    CTCFireheartMinigame(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCFireheartMinigame();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
private:
};

 CTCFireheartMinigame* Make_007e7eb0(CThing & a0) { return new CTCFireheartMinigame(a0); }          // scaffolding: writes the table and with it this function
