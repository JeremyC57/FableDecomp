exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
TX={'00a18f00':('CNavigatorFlyer::MoveToNavLineOfSightProximity(...) -- the same as MoveToPosProximity: a jump through slot 4 with the arguments in place','slot 5 of the class table 0x0129CB54'),
'00a18f20':('CNavigatorFlyer::CalculateRouteFromTo(...) -- empty: a flyer needs no route','slot 14 of the class table 0x0129CB54'),
'00a19b20':("CNavigatorFlyer::`scalar deleting destructor'(unsigned int)",'slot 0 of the class table 0x0129CB54'),
'00a19ac0':('CNavigatorBase::CreateLineList(...) -- empty in the base class','slot 17 of the class tables 0x0129D4A4 and 0x0129CB54')}
_c=com
def com(a):
    if a in TX: return [f'// {TX[a][0]}',f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {TX[a][1]}.']
    return _c(a)
F='#define FABLE_RETAIL_CNAVIGATORBASE\n#define FABLE_RETAIL_CNAVIGATORFLYER\n#include "engine/C2DVector.h"\n#include "stlport/fable_containers.h"\n#include "engine/CNavigatorFlyer.h"\n\n'
RV='std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&'
put('00a18f00','?MoveToNavLineOfSightProximity@CNavigatorFlyer@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MMAAV3@_N22222M@Z',F+'''ENavigatorReturn CNavigatorFlyer::MoveToNavLineOfSightProximity(const C3DVector& current_pos, const C3DVector& destination, float speed, float proximity, C3DVector& new_pos, bool b0, bool b1, bool b2, bool b3, bool b4, bool b5, float f)
{
    return MoveToPosProximity(current_pos, destination, speed, proximity, new_pos, b0, b1, b2, b3, b4, b5, f);
}
''')
put('00a18f20','?CalculateRouteFromTo@CNavigatorFlyer@@UAEXABVC3DVector@@0AAV?$vector@U?$pair@VC2DVector@@E@std@@V?$allocator@U?$pair@VC2DVector@@E@std@@@2@@std@@@Z',F+'void CNavigatorFlyer::CalculateRouteFromTo(const C3DVector&, const C3DVector&, '+RV+')\n{\n}\n')
put('00a19ac0','?CreateLineList@CNavigatorBase@@UAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z','#define FABLE_RETAIL_CNAVIGATORBASE\n#include "engine/C3DVector.h"\n#include "stlport/fable_containers.h"\n#include "engine/CNavigatorBase.h"\n\nvoid CNavigatorBase::CreateLineList(std::vector<C3DVector, std::allocator<C3DVector> >&)\n{\n}\n')
put('00a18f70','?Create@CNavigatorFlyer@@SIPAV1@AAVCNavigatorManager@@ABVCNavigatorExternalInterface@@@Z','''#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORFLYER
#define FABLE_RETAIL_CNAVIGATORFLYER_CREATE
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#include "fable_string.h"
#include "engine/CNavigatorFlyer.h"
#include "engine/CNavigatorManager.h"

CNavigatorFlyer* __fastcall CNavigatorFlyer::Create(CNavigatorManager& manager, const CNavigatorExternalInterface& external_interface)
{
    CNavigatorFlyer* navigator = new CNavigatorFlyer(manager, external_interface);
    navigator->PostConstructionInit(manager);
    return navigator;
}
''')
LE['00a19b20']='??_GCNavigatorFlyer@@UAEPAXI@Z'; thin('00a19b20','00a18f70')
h=open('rebuild/include/engine/CNavigatorFlyer.h').read()
h=h.replace('''public:
#endif
 virtual ENavigatorReturn MoveToPos(''','''public:
#endif
#ifdef FABLE_RETAIL_CNAVIGATORFLYER_CREATE
 // Opt-in (row 0x00A18F70): both PDBs; Fable.exe has the protected constructor expanded in Create only. Without _CTOR_PASS31.
 static CNavigatorFlyer* __fastcall Create(CNavigatorManager& manager, const CNavigatorExternalInterface& external_interface);   // 0x00A18F70
protected:
 CNavigatorFlyer(CNavigatorManager& manager, const CNavigatorExternalInterface& external_interface) : CNavigatorBase(manager, 4, external_interface) {}
public:
#endif
 virtual ENavigatorReturn MoveToPos(''',1); assert 'FLYER_CREATE' in h
open(K+'hdr/CNavigatorFlyer.h','w').write(h)
