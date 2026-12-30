// CWorld::ConvertWorldToISMThingyPath(const CWideString& world, bool xbox, bool runtime) -- builds the level-file path for a world: Data\\Levels\\ + the world's file name + the ism extension variant (_RT_XB / _RT / _XB / plain by the runtime and Xbox flags)
// Leaf: ?ConvertWorldToISMThingyPath@CWorld@@QBE?AVCWideString@@ABV2@_N1@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049D6B0, 189 bytes (padded to 192), `ret 10h` (hidden result + three arguments;
//   `this` is never read). PDB name ?ConvertWorldToISMThingyPath@CWorld@@QBE?AVCWideString@@ABV2@_N1@Z. Twin of 0x0049D550.
// Callees: CWideString() 0x0099AED0, SplitPath 0x00997620 (`__fastcall`: path ecx, drive edx, directory/name/extension on
//   the stack), the levels-directory getter 0x0041A410 (`__fastcall`, hidden result in ecx), operator+(const
//   CWideString&, const CWideString&) 0x0099BE70 and operator+(const CWideString&, const wchar_t*) 0x0099BF30
//   (`__fastcall`, hidden result ecx, left edx), CWideString::operator= 0x0099B7D0, copy ctor 0x0099B720, ~CWideString
//   0x0099B510. Strings L"_RT_XB.ism" 0x01238C28, L"_RT.ism" 0x01238C18, L"_XB.ism" 0x01238C08, L".ism" 0x01238BFC.
// Shape: four complete `name = Dir() + name + L"...";` statements under the runtime/xbox ifs, cross-jumped by VC (a
//   ternary on the literal loads it into eax first); the extension is pushed first (the outer + takes it from the
//   stack), then &name for the inner +; the temporaries land in the dead argument slots;
//   `return name;` copies into the hidden result (no NRVO).
// The unit holds the overload with the path alone, 0x0049DEC0, too (Option S): it expands this one.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_STATICMAPEXPORT
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CWorld.h"
namespace NResourceDirectoryNames { CWideString __fastcall GetStaticMapDir(); }   // 0x0041A410 (L"Data\\Levels\\", hidden result in ecx; Ego_r + FableWin)

extern bool g_bRuntimeLevelFiles;                  // 0x013B8616

CWideString CWorld::ConvertWorldToISMThingyPath(const CWideString& world, bool xbox, bool runtime) const
{
    CWideString name;
    CAFile::SplitPath(world, 0, 0, &name, 0);
    if (runtime) {
        if (xbox)
            name = NResourceDirectoryNames::GetStaticMapDir() + name + L"_RT_XB.ism";
        else
            name = NResourceDirectoryNames::GetStaticMapDir() + name + L"_RT.ism";
    }
    else {
        if (xbox)
            name = NResourceDirectoryNames::GetStaticMapDir() + name + L"_XB.ism";
        else
            name = NResourceDirectoryNames::GetStaticMapDir() + name + L".ism";
    }
    return name;
}

CWideString CWorld::ConvertWorldToISMThingyPath(const CWideString& world) const
{
    return ConvertWorldToISMThingyPath(world, false, g_bRuntimeLevelFiles);
}
