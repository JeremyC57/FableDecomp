// CMouseDX::CMouseDX(CInputManagerDX&, bool) -- DirectInput mouse: CMouse base, no device yet, unit mouse step, input enabled and cursor drawn, event buffers cleared, Windows cursor shown unless exclusive, engine cursor enabled, then SetExclusiveMode
// Leaf: ??0CMouseDX
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Count->Info are the header CCountedPointer's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB5D00, 188 bytes (`ret 8`). Vtable 0x0129EA14 (CMouseDX).
// Callees: CMouse::CMouse(CInputManagerDX*, bool) 0x00A66F20; CMouse::EmptyEventStore 0x00A66B10 (protected, Ego_r.pdb / FableWin.pdb ?EmptyEventStore@CMouse@@IAEXXZ; zeroes NoStoredEvents;
// manifest label "CGameEventPackage::Clear" is a propagated byte-twin); USER32 ShowCursor (import 0x01440350);
// GFGetSystemManager 0x009A4EC0 (`__fastcall`); CMouseDX::SetExclusiveMode(bool) 0x00AB5710 (called directly: in the ctor).
// The engine cursor primitive is a COM-style (`__stdcall`, `this` pushed) interface; slot 12 (+0x30) enables the cursor.
// Layout (retail = PDB - 8 after CMouse, whose STLport list is the 4-byte sentinel pointer, not 12): CMouse 0x3414
// (NoStoredEvents +0x3404, NoEventScansRunning +0x3408); Pos +0x3414, DMouse +0x341c, InputManagerDX +0x3420,
// Acquired +0x3424, MouseStep +0x3428, the five NonExclusiveOldButton flags +0x342c, NonExclusiveOldMouseX/Y +0x3434,
// ExclusiveMode +0x343c, InputEnabled +0x343d, ForceRecentre +0x343e, DrawingCursor +0x343f,
// ExclusiveModeData +0x3440 (256 DIDEVICEOBJECTDATA), ExclusiveModeEventsCount +0x4840, NoExclusiveModeEvents +0x4844,
// LMBOn/MMBOn/RMBOn/Filtering +0x4848, LastUpdateMovement +0x484c, CursorGraphic +0x4858 (CCountedPointer<CSurface>).
// Shape: only InputManagerDX and the CursorGraphic counted pointer are initialisers (stored right after the vptr);
// the remaining fields are body assignments in retail's store order around the EmptyEventStore call.
// Types that the virtual functions below name (declarations only)
class C2DVector;
class CSurface;
class CInputManager { public: };
class CInputManagerDX : public CInputManager { public: };
class CSurface;

extern "C" __declspec(dllimport) int __stdcall ShowCursor(int show);   // USER32, IAT 0x01440350

class C2DVector { public: float X, Y; };
#include "engine/C3DVector.h"

struct DIDEVICEOBJECTDATA {                // dinput.h, DIRECTINPUT_VERSION 0x0800: 20 bytes
    unsigned long dwOfs;
    unsigned long dwData;
    unsigned long dwTimeStamp;
    unsigned long dwSequence;
    unsigned long uAppData;
};

struct IDirectInputDevice8W;

#include "engine/CCountedPointer.h"

struct CEngineCursorPrimitive {            // COM-style engine interface
    virtual void __stdcall v00();
    virtual void __stdcall v01();
    virtual void __stdcall v02();
    virtual void __stdcall v03();
    virtual void __stdcall v04();
    virtual void __stdcall v05();
    virtual void __stdcall v06();
    virtual void __stdcall v07();
    virtual void __stdcall v08();
    virtual void __stdcall v09();
    virtual void __stdcall v10();
    virtual void __stdcall v11();
    virtual void __stdcall SetCursorEnabled(int enabled);   // slot 12 (+0x30)
};

struct CEngineDisplay {
    unsigned char _pad[0x58];
    CEngineCursorPrimitive* PCursorPrimitive;   // +0x58
};

class CSystemManager { public:
    unsigned char _pad[0x60];
    CEngineDisplay* PDisplay;              // +0x60
};

CSystemManager* __fastcall GFGetSystemManager();   // 0x009A4EC0

#include "engine/CBaseClassNonCopyable.h"
class CMouse : public CBaseClassNonCopyable { public:                            // vtable 0x0129DBC4, retail 0x3414 bytes
    virtual ~CMouse();
    virtual void GetPos(C2DVector*) const = 0;
    virtual const C2DVector& PeekPos() const = 0;
    virtual C2DVector PeekScreenPos() const = 0;
    virtual void SetPos(const C2DVector*) = 0;
    virtual void Update() = 0;
    virtual bool SetExclusiveMode(bool) = 0;
    virtual void SetInputOn(bool) = 0;
    virtual void SetRecentringOn(bool) = 0;
    virtual bool IsRecentringOn() const = 0;
    virtual void SetDrawCursor(bool) = 0;
    virtual bool IsDrawingCursor() const = 0;
    virtual void SetMouseFiltering(bool) = 0;
    virtual void SetMouseCursor(const CSurface&) = 0;
    virtual void SetHasInputFocus(bool);
    virtual bool IsLMBDown() const = 0;
    virtual bool IsMMBDown() const = 0;
    virtual bool IsRMBDown() const = 0;

    unsigned char _events[0x3400];         // +0x04 EventStore (256 CInputEvent)
    long          NoStoredEvents;          // +0x3404
    long          NoEventScansRunning;     // +0x3408
    void*         MaintainedEventsList;    // +0x340c (STLport list sentinel)
    long          InputManager;            // +0x3410
    CMouse(CInputManager& manager, bool exclusiveMode);     // 0x00A66F20
protected:
    void EmptyEventStore();                // 0x00A66B10
};

struct CMouseDX : CMouse {                 // vtable 0x0129EA14
    C2DVector              Pos;                            // +0x3414
    IDirectInputDevice8W*  DMouse;                         // +0x341c
    CInputManagerDX*       InputManagerDX;                 // +0x3420
    bool                   Acquired;                       // +0x3424
    float                  MouseStep;                      // +0x3428
    bool                   NonExclusiveOldButton0Pressed;  // +0x342c
    bool                   NonExclusiveOldButton1Pressed;  // +0x342d
    bool                   NonExclusiveOldButton2Pressed;  // +0x342e
    bool                   NonExclusiveOldButton3Pressed;  // +0x342f
    bool                   NonExclusiveOldButton4Pressed;  // +0x3430
    float                  NonExclusiveOldMouseX;          // +0x3434
    float                  NonExclusiveOldMouseY;          // +0x3438
    bool                   ExclusiveMode;                  // +0x343c
    bool                   InputEnabled;                   // +0x343d
    bool                   ForceRecentre;                  // +0x343e
    bool                   DrawingCursor;                  // +0x343f
    DIDEVICEOBJECTDATA     ExclusiveModeData[256];         // +0x3440
    long                   ExclusiveModeEventsCount;       // +0x4840
    long                   NoExclusiveModeEvents;          // +0x4844
    bool                   LMBOn;                          // +0x4848
    bool                   MMBOn;                          // +0x4849
    bool                   RMBOn;                          // +0x484a
    bool                   Filtering;                      // +0x484b
    C3DVector              LastUpdateMovement;             // +0x484c
    CCountedPointer<CSurface> CursorGraphic;               // +0x4858
    virtual ~CMouseDX();
    virtual void GetPos(C2DVector*) const;
    virtual const C2DVector& PeekPos() const;
    virtual C2DVector PeekScreenPos() const;
    virtual void SetPos(const C2DVector*);
    virtual void Update();
    virtual bool SetExclusiveMode(bool);
    virtual void SetInputOn(bool);
    virtual void SetRecentringOn(bool);
    virtual bool IsRecentringOn() const;
    virtual void SetDrawCursor(bool);
    virtual bool IsDrawingCursor() const;
    virtual void SetMouseFiltering(bool);
    virtual void SetMouseCursor(const CSurface&);
    virtual void SetHasInputFocus(bool);
    virtual bool IsLMBDown() const;
    virtual bool IsMMBDown() const;
    virtual bool IsRMBDown() const;

    CMouseDX(CInputManagerDX& manager, bool exclusiveMode);
    
};

CMouseDX::CMouseDX(CInputManagerDX& manager, bool exclusiveMode)
    : CMouse(manager, exclusiveMode)
    , InputManagerDX(&manager)
{
    DMouse = 0;
    MouseStep = 1.0f;
    InputEnabled = true;
    NoEventScansRunning = 0;
    EmptyEventStore();
    ForceRecentre = false;
    DrawingCursor = true;
    ExclusiveModeEventsCount = 0;
    NoExclusiveModeEvents = 0;
    LMBOn = false;
    MMBOn = false;
    RMBOn = false;
    Filtering = false;
    ShowCursor(!exclusiveMode);
    GFGetSystemManager()->PDisplay->PCursorPrimitive->SetCursorEnabled(1);
    SetExclusiveMode(exclusiveMode);
}