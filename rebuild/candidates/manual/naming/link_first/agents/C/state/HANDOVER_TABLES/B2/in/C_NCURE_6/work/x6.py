N='SCRATCH/lanes/CB3/nc6/'
D=lambda s:''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
def rd(r):return open(N+'k/%s.cpp'%r).read()
def wr(r,t):open(N+'t/%s.cpp'%r,'w').write(t.rstrip()+'\n')
# 00660dd8 -> CThing::GetTC<CTCVillageMember>
wr('00660dd8','''// CThing::GetTC<CTCVillageMember>(CTCVillageMember** ptc) -- the village-member component of the thing: the presence test, then the sorted component map
// Leaf: ??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00660DD8, 75 bytes; no caller is left in Fable.exe's callers table (every call was expanded).
// Callees: std::bitset<274>::test 0x00410DE0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (the non-const one).
// Name: FableWin.pdb and Ego_d.pdb ??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z; 0x23 is TCI_VILLAGE_MEMBER.
// Shape: the shared template of engine/CThing.h (FABLE_RETAIL_CTHING_GETTC_EXPANDED) in a unit compiled for size.
'''+D('CTCBASE CTHING CTHING_GETTC_EXPANDED TRADE_COMPONENT_QUERY_PASS33 STLP_BITSET_TEST_DECL CVECTORMAP_LOWERBOUND_SPEED_OWNER CCHARSTRING CCLASS DEF_CLASS_BASE')+'''#include "engine/CThing.h"
#include "engine/CTCVillageMember.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // the instance is written at the end of the file, in the mode that holds there
#endif
template bool CThing::GetTC<CTCVillageMember>(CTCVillageMember**);
''')
# 005c552c
t=rd('005c552c');i=t.index('class CWeaponDef : public');j=t.index('void CTCInventoryWeapons::RemoveWeapons')
h=t[:i].replace('#include "engine/CTCInventoryItem.h"\n','#include "engine/CTCInventoryItem.h"\n#include "engine/CWeaponDef.h"\n#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"\n#include "engine/CTCCarrying.h"\n#include "engine/CTCInventoryWeapons.h"\n#include "engine/CDefClassBase_GetSubDef.h"\n')
h=h.replace('#define FABLE_RETAIL_CTCBASE\n','#define FABLE_RETAIL_CTCBASE\n'+D('CCHARSTRING CWIDESTRING CDEFSTRINGTABLE CRESOURCELIST CDEFINITIONMANAGER CTCINVENTORYBASE CTCINVENTORYWEAPONS_METHODS CTCGRAPHICAPPEARANCE CTCGRAPHICAPPEARANCE_MOVEMENT CTCGRAPHICAPPEARANCE_SETMAINGRAPHIC CTCCARRYING_REMOVETHING CTCCARRYING_REMOVEALLPRIMARY CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY'),1)
wr('005c552c',h+t[j:].replace('MainGraphic.RenderSizeX','GetMainGraphic().RenderSizeX'))
