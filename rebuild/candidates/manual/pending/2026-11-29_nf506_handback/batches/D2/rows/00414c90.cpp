// CTBaseSingleton<CConsole>::Get() -- create the console singleton on first use, return it
// Leaf: ?Get@?$CTBaseSingleton@VCConsole@@@@SIAAVCConsole@@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x00414C90, 69 bytes, `ret` (static __fastcall, no arguments); many callers (0x00414C49, 0x00414C78,
// 0x004176B0, ...); Ego_r.pdb ?Get@?$CTBaseSingleton@VCConsole@@@@SIAAVCConsole@@XZ.
// Catalog label CTBaseSingleton<CCodeSectionManager>::Get is wrong: the object built is 0x9c bytes by the constructor
// 0x009ECD80, whose vtable 0x0129C600 carries RTTI .?AVCConsole@@ (bases CConsole, CTBaseSingleton<CConsole>).
// Body: if (!Instance.Data) Instance.Reset(new CConsole) (operator new 0x00BFEA1A, null-checked; CCountedPointer::Reset
// 0x00413520 on the static at 0x013CAA40); return *Instance.Data (both paths duplicated by the compiler).
// Shape: /O2 (16-aligned entry).
#include <new>
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingleton {
public:
    virtual ~CTBaseSingleton() {}
private:
    static CCountedPointer<T> PClass;                  // 0x013CAA40 for CConsole (private static, Ego_d ?PClass@...0V...A)
public:
    static T& __fastcall Get()
    {
        if (!PClass.Data)
            PClass.Reset(new T);
        return *PClass.Data;
    }
};
class CConsole : public CTBaseSingleton<CConsole> {
public:
    CConsole();                                          // 0x009ECD80
    unsigned char _body[0x9c - 4];
};
template CConsole& __fastcall CTBaseSingleton<CConsole>::Get();
// Naming (NF506 item 2, F505-2): the stand-in public static `Instance` (?Instance@?$CTBaseSingleton@VCConsole@@@@2V?$CCountedPointer@VCConsole@@@@A)
// respelled onto the datum 0x013CAA40's PDB name, the private static ?PClass@?$CTBaseSingleton@VCConsole@@@@0V?$CCountedPointer@VCConsole@@@@A
// (Ego_d carved name; the shared CTBaseSingleton header's member). Bytes unchanged.
