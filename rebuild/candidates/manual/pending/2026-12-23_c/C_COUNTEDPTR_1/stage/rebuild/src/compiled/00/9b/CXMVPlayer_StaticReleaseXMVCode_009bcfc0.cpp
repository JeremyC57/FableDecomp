// CXMVPlayer::StaticReleaseXMVCode() -- drop one request for the XMV movie-player code; unload the section when none remain, clamping the count at zero
// Leaf: ?StaticReleaseXMVCode@CXMVPlayer@@SIXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BCFC0, 90 bytes (+ int3 padding), plain `ret`.
// Label: catalogued as `StaticReleaseXMVCode` (module _global); FableWin.pdb `?StaticReleaseXMVCode@CXMVPlayer@@SIXXZ`.
// Callees: CCodeSectionManager::UnloadSection(unsigned long) @ 0x009F02F0 (+ the inlined singleton Get below).
// Identity: FableWin.pdb names the three statics CXMVPlayer::StaticLoadXMVCode / StaticReleaseXMVCode /
// GlobalRegisterPlayer (`SIXXZ`: static __fastcall void()); RegisterSection("XMV", "Xbox Movie Player Code") @ 0x009BD020
// stores the handle these two load and unload.
// Singleton: CTBaseSingleton<CCodeSectionManager>::Get() (FableWin `SIAAVCCodeSectionManager@@XZ`) is inlined: if the
// static CCountedPointer @ 0x013CAA68 is null, Reset(new CCodeSectionManager) (operator new 0x00BFEA1A, 0x2C bytes,
// ctor 0x009F0320, Reset 0x00413590 -- the landed CCodeSectionManagerSingleton::Get 0x00414CE0 is the same body);
// the new-expression's null test gives `xor eax,eax` on the failed path. Get must be `__forceinline` (plain inline
// stays an out-of-line call in the load/release pair).
// Globals: 0x013CA7E0 section handle, 0x013CA7E4 load count, 0x013CA7E8 registered flag (no PDB names: descriptive
// static members).
// Shape: `if (--count == 0) Get().UnloadSection(handle);` (`dec dword ptr ; jne`), then a signed clamp
// `if (count < 0) count = 0;` re-reading the count (`jge` over an immediate store).

#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (CCodeSectionManager 0x00413300): only declared here
#include "fable_compiler.h"
class CCharString {
public:
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
private:
    void* PStringData;
};

#include "engine/CCountedPointer.h"


class CCodeSectionManager {                             // retail 0x2C bytes (vtable + three STLport maps + flag)
public:
    CCodeSectionManager();                              // 0x009F0320
    unsigned long RegisterSection(CCharString shortName, CCharString longName, bool loadNow, bool canUnload);   // 0x009F05A0
    void LoadSection(unsigned long handle);             // 0x009F02C0
    void UnloadSection(unsigned long handle);           // 0x009F02F0
private:
    unsigned long _body[0x2C / 4];
};

template <class T> class CTBaseSingleton {
public:
    static FABLE_FORCEINLINE T& __fastcall Get()
    {
        if (PClass.IsNull())
            PClass.Reset(new T);
        return *PClass;
    }
private:
    static CCountedPointer<T> PClass;                 // 0x013CAA68 for CCodeSectionManager (private static, Ego_d ?PClass@...0V...A)
public:
};

class CXMVPlayer {
public:
    static void __fastcall StaticLoadXMVCode();
    static void __fastcall StaticReleaseXMVCode();
    static void __fastcall GlobalRegisterPlayer();
    static unsigned long XMVCodeSection;                // 0x013CA7E0 (handle from RegisterSection)
    static long          XMVCodeLoadCount;              // 0x013CA7E4
    static bool          PlayerRegistered;              // 0x013CA7E8
};

void __fastcall CXMVPlayer::StaticReleaseXMVCode()
{
    if (--XMVCodeLoadCount == 0)
        CTBaseSingleton<CCodeSectionManager>::Get().UnloadSection(XMVCodeSection);
    if (XMVCodeLoadCount < 0)
        XMVCodeLoadCount = 0;
}
// Naming (NF506 item 2, F505-2): the stand-in public static `Instance` (?Instance@?$CTBaseSingleton@VCCodeSectionManager@@@@2V?$CCountedPointer@VCCodeSectionManager@@@@A)
// respelled onto the datum 0x013CAA68's PDB name, the private static ?PClass@?$CTBaseSingleton@VCCodeSectionManager@@@@0V?$CCountedPointer@VCCodeSectionManager@@@@A
// (Ego_d carved name; the shared CTBaseSingleton header's member). Bytes unchanged.
