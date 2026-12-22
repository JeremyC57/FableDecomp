// CShaderStats::CShaderStats() -- (anonymous-namespace class) shader-change statistics object: base CBaseClass, both current shader names start as NoneStr, both change maps start empty
// Leaf: ??0CShaderStats@?A0x82d06bfc@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098DD10, length 128 bytes (126 + int3 padding), plain `ret`.
// PDB (Ego_r, donor 0x00AE8B40): ??0CShaderStats@?A0x9e483253@@QAE@XZ; RTTI vtable 0x0129A078 (?A0x2365ad56::CShaderStats).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CCharString copy ctor @ 0x0099EC30 (from CShaderStats::NoneStr
// @ 0x013BC440, twice), malloc @ 0x00BFEA0E (each map's 0x1C-byte header node).
// Caller: the dynamic initializer @ 0x01223CE5 (the file-static stats object).
// Label: the manifest's "NHeroInformationScreens_CBase_ctor" is propagated; the PDB names CShaderStats.
// Layout (Ego_r): CurrentPixelShaderName +0x04, PixelShaderChanges +0x08 (map<pair<CCharString,CCharString>,
// CInitialisedValue<unsigned long,0> >), CurrentVertexShaderName +0x14 (+0x18 in the debug build; the STLport map is 12
// bytes, the debug Dinkumware one 16), VertexShaderChanges +0x18.
// Shape: STLport 4.6 _Rb_tree default ctor inlined twice -- _Rb_tree_base nulls the header then allocates it
// (allocate(1) = malloc(0x1C)), node count 0, then _M_empty_initialize (red colour, null root, leftmost/rightmost =
// header, each through a reload of the header pointer).
// Unit (Option S): this file is the owner of the file's statistics class. Thin rows that include it: the destructor 0x0098DD90, the scalar
//   deleting destructor 0x0098DE70, the dynamic initializer 0x01223CE0 and the atexit destructor 0x0122A4B0 of the object ShaderStats.
// The destructor is implicit (Ego_r.pdb and FableWin.pdb flag it compiler-generated; retail's body stores no vftable).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

namespace {

template <class T, int Initial> class CInitialisedValue {
public:
    T Value;
};

class CShaderStats : public CBaseClass {
public:
    static const CCharString NoneStr;           // 0x013BC440, defined by the row 0x01223CC0
    CCharString CurrentPixelShaderName;         // +0x04
    std::map<std::pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> > PixelShaderChanges;   // +0x08
    CCharString CurrentVertexShaderName;        // +0x14
    std::map<std::pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> > VertexShaderChanges;  // +0x18
    CShaderStats();
};

CShaderStats::CShaderStats()
    : CurrentPixelShaderName(NoneStr), CurrentVertexShaderName(NoneStr)
{
}

CShaderStats ShaderStats;                       // 0x013BC444 (S_LDATA32 `anonymous namespace'::ShaderStats in both PDBs)

}   // namespace
