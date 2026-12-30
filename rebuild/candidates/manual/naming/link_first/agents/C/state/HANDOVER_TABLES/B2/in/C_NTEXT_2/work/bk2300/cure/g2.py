def w(r,t): open(r+'.cpp','w').write(t.lstrip('\n'))
w('00655145','''
// CIntelligentPointer<const CThingPhysical>::CIntelligentPointer(const CThingPhysical* pointer) -- the base, the class table of this instance, then SetPItem
// Leaf: ??0?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAE@PBVCThingPhysical@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655145, 31 bytes; size-optimised TU. The class table it stores is 0x0125A294 (RTTI .?AV?$CIntelligentPointer@$$CBVCThingPhysical@@@@).
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CIntelligentPointer.h"
template CIntelligentPointer<const CThingPhysical>::CIntelligentPointer(const CThingPhysical*);
''')
w('00672210','''
// std::__copy_backward_ptrs(ENavigatorType* first, ENavigatorType* last, ENavigatorType* result, const __false_type&) -- STLport 4.6: a counted copy from the back
// Leaf: ??$__copy_backward_ptrs@PAW4ENavigatorType@@PAW41@@std@@YIPAW4ENavigatorType@@PAW41@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00672210, 36 bytes, `__fastcall`, `ret 8`. Caller: std::__linear_insert 0x006721C0.
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureDef.h"
template ENavigatorType* std::__copy_backward_ptrs(ENavigatorType*, ENavigatorType*, ENavigatorType*, const std::__false_type&);
''')
w('006a73f0','''
// CThingFilter_IsIncapacitated::operator()(const CThing& thing) const -- NCreatureMode::IsIncapacitated 0x0085F0C0
// Leaf: ??RCThingFilter_IsIncapacitated@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A73F0.
#include "engine/NCreatureMode.h"
#include "engine/TargetingInteractionFilters_pass24.h"
bool CThingFilter_IsIncapacitated::operator()(const CThing& thing) const
{
    return NCreatureMode::IsIncapacitated(thing);
}
''')
w('006aeb60','''
// CTCRegionFollower::IsRegionFollower(const CThing* thing) const -- whether the thing stands in the list of followers
// Leaf: ?IsRegionFollower@CTCRegionFollower@@QBE_NPBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AEB60, 56 bytes, `ret 4`. Callee: CBaseIntelligentPointer::GetPItem 0x00A01B50 on each node (+8).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CTCREGIONFOLLOWER_FOLLOWERLIST
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCRegionFollower.h"
bool CTCRegionFollower::IsRegionFollower(const CThing* thing) const
{
    if (thing) {
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = Followers.begin(); it != Followers.end(); ++it) {
            if ((*it).Get() == thing)
                return true;
        }
    }
    return false;
}
''')
A='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_FINDMAXZINCELL
#define FABLE_RETAIL_CWORLDMAP_SOUNDTHEMEATBLOCK
#define FABLE_RETAIL_CWORLDMAP_THEMEFACENORMAL
#define FABLE_RETAIL_CWORLDMAP_GETSOUNDTHEMESDISABLED
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DCoordI.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAtmosProcess.h"
'''
w('006b1580','''
// CAtmosProcess::CMyAtmosMap::GetBlockValue(const C2DCoordI& block) -- the sound theme of the block; 0 without a game or while the map's sound themes are off
// Leaf: ?GetBlockValue@CMyAtmosMap@CAtmosProcess@@UAEJABVC2DCoordI@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B1580, 50 bytes; class table 0x0125D47C slot 0.
// Callees: CWorld slot 12 GetWorldMap (twice), CWorldMap::GetSoundThemeAtBlock 0x0063A6E0 (tail jump).
// Shape: the second map is a named local; without it the argument is pushed before the virtual call.
'''+A+'''long CAtmosProcess::CMyAtmosMap::GetBlockValue(const C2DCoordI& block)
{
    if (CMainGameComponent::Get()) {
        if (!CMainGameComponent::Get()->GetWorld().GetWorldMap().GetSoundThemesDisabled()) {
            const CWorldMap& map = CMainGameComponent::Get()->GetWorld().GetWorldMap();
            return map.GetSoundThemeAtBlock(block);
        }
    }
    return 0;
}
''')
w('006b15c0','''
// CAtmosProcess::CMyAtmosMap::GetBlockHeight(const C2DCoordI& block) -- the height of the ground at the block; 0 without a game or while the map's sound themes are off
// Leaf: ?GetBlockHeight@CMyAtmosMap@CAtmosProcess@@UAEMABVC2DCoordI@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B15C0, 54 bytes; class table 0x0125D47C slot 1.
// Callees: CWorld slot 12 GetWorldMap (twice), CWorldMap::GetGroundSizeZAtBlock 0x0063A660.
// Shape: the map and the height are named locals; Fable.exe calls and does not jump.
'''+A+'''float CAtmosProcess::CMyAtmosMap::GetBlockHeight(const C2DCoordI& block)
{
    if (CMainGameComponent::Get()) {
        if (!CMainGameComponent::Get()->GetWorld().GetWorldMap().GetSoundThemesDisabled()) {
            const CWorldMap& map = CMainGameComponent::Get()->GetWorld().GetWorldMap();
            float height = map.GetGroundSizeZAtBlock(block);
            return height;
        }
    }
    return 0.0f;
}
''')
w('006b5fb0','''
// CIDrawEnvironmentParams::CThemeChannel::CThemeChannel() -- the constructor of both PDBs: the three texture sets start empty, colours and scalers stay unset
// Leaf: ??0CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B5FB0, 90 bytes. No callees.
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#include "engine/C3DVector.h"
#include "engine/CIDrawEnvironment.h"
CIDrawEnvironmentParams::CThemeChannel::CThemeChannel()
{
}
''')
w('005bc277','''
// std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>, scalar deleting destructor -- destroys the morph set (+0x0C), then frees the pair for bit 0 of the flags
// Leaf: ??_G?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC277, 31 bytes, `ret 4`; size-optimised TU. Caller: std::__destroy_aux 0x005BC29E.
// Callees: ~vector<CEngineTextureMorph> 0x005BC0D3, operator delete 0x00BFE9BC.
// Form: STLport's std::_Destroy of the pair calls it; the compiler writes the deleting destructor for that call.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_containers.h"
template void std::_Destroy(std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>*);
''')
w('0059332f','''
// std::list<pair<NUISystem::CComponent*, NUISystem::CComponent*> >::_M_create_node(const value_type& value) -- STLport 4.6: a new node with a copy of the value
// Leaf: ?_M_create_node@?$list@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@IAEPAU?$_List_node@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@ABU?$pair@PAVCComponent@NUISystem@@PAV12@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059332F, 34 bytes, `ret 4`; size-optimised TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
typedef std::pair<NUISystem::CComponent*, NUISystem::CComponent*> Value;
template std::_List_node<Value>* std::list<Value>::_M_create_node(const Value&);
''')

IV='''#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
@@#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CTCInventory.h"
'''
w('00581cfd','''
// CTCInventory::GetContextSensitiveItemGraphicIndex(long index) const -- the graphic of the context-sensitive item in the slot, 0 for an empty slot
// Leaf: ?GetContextSensitiveItemGraphicIndex@CTCInventory@@QBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581CFD, 45 bytes, `ret 4`; size-optimised TU with a frame pointer.
// Callee: CTCInventoryItem::GetEngineGraphic(long) 0x005D96A0 (static, a CEngineGraphic by hidden result).
'''+IV.replace('@@','#define FABLE_RETAIL_CTCINVENTORYITEM\n#define FABLE_RETAIL_CTCINVENTORYITEM_ENGINEGRAPHIC\n')+'''#include "engine/CEngineGraphic.h"
#include "engine/CTCInventoryItem.h"
long CTCInventory::GetContextSensitiveItemGraphicIndex(long index) const
{
    if (ContextSensitiveItems[index] > 0)
        return CTCInventoryItem::GetEngineGraphic(ContextSensitiveItems[index]).BankIndex;
    return 0;
}
''')
w('00581d4e','''
// CTCInventory::GetContextSensitiveItemButtonIndex(long item) const -- the slot of the item among the context-sensitive ones, -1 when it is not there
// Leaf: ?GetContextSensitiveItemButtonIndex@CTCInventory@@QBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581D4E, 64 bytes, `ret 4`; size-optimised TU. No callees.
'''+IV.replace('@@','')+'''long CTCInventory::GetContextSensitiveItemButtonIndex(long item) const
{
    for (unsigned long i = 0; i < ContextSensitiveItems.size(); ++i) {
        if (ContextSensitiveItems[i] == item)
            return i;
    }
    return -1;
}
''')
w('005cc6c0','''
// CPersistTraits<long>::TransferOut(CPersistContext& context, CCharString& out, const long& value) -- writes the value as text
// Leaf: ?TransferOut@?$CPersistTraits@J@@QAEXAAVCPersistContext@@AAVCCharString@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC6C0, 31 bytes, `ret 0Ch`. Caller: 0x005D8C44. Callee: CPersistTraitsSLONG::TransferOut 0x009E2560.
// Shape: the value goes through a copy that lies in the argument slot.
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT_LONG
#include "engine/CPersistTraits.h"
template <> void CPersistTraits<long>::TransferOut(CPersistContext& context, CCharString& out, const long& value)
{
    long copy = value;
    CPersistTraitsSLONG::TransferOut(context, out, copy);
}
''')
