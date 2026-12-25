// Leaf: ??0CUILocaleGraphicsDef@NUISystem@@QAE@XZ
// NUISystem::CUILocaleGraphicsDef::CUILocaleGraphicsDef() -- the parent-def base (0x00430370), this class's vtable (0x01235344), the map at +0x3c (std::map<EWorldMapNameGraphic, unsigned long>::map @ 0x00453309), then the three words at +0x48..+0x50 cleared
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045A0EE, length 37 bytes.
// The chunk label "CIcicleData::CIcicleData" is propagated; the vtable names the class (rtti-vtables.tsv).
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#pragma optimize("s", on)   // size-optimized def unit, as the deleting destructor 0x0045A117 shows (`pop ecx` after the free)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
enum EWorldMapNameGraphic;
typedef std::map<EWorldMapNameGraphic, unsigned long > CRegionNameGraphicMap;
template <> std::map<EWorldMapNameGraphic, unsigned long >::map();   // 0x00453309
namespace NUISystem {
class CUILocaleGraphicsDef : public CParentDefClassBase { public:   // vtable 0x01235344
    virtual void Transfer(CPersistContext& context);              // ?Transfer@CUILocaleGraphicsDef@NUISystem@@UAEXAAVCPersistContext@@@Z
    virtual void Copy(const CDefClassBase* other);                // ?Copy@CUILocaleGraphicsDef@NUISystem@@UAEXPBVCDefClassBase@@@Z
    virtual unsigned long GetSizeofClass();                       // ?GetSizeofClass@CUILocaleGraphicsDef@NUISystem@@UAEKXZ
    CRegionNameGraphicMap WorldMapRegionName;                // +0x3c (Ego_r.pdb: std::map<EWorldMapNameGraphic,unsigned long> WorldMapRegionName)
    long               m_48;                       // +0x48 (Ego_r.pdb: std::vector<unsigned long> HelpScreenGraphics, three words)
    long               m_4c;                       // +0x4c
    long               m_50;                       // +0x50
    CUILocaleGraphicsDef();
    virtual ~CUILocaleGraphicsDef();                       // 0x0045A133
};

CUILocaleGraphicsDef::CUILocaleGraphicsDef()
    : CParentDefClassBase(), WorldMapRegionName(), m_48(0), m_4c(0), m_50(0)
{
}
}
