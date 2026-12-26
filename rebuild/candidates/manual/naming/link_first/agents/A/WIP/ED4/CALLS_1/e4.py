import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
edf('rebuild/include/engine/CDefendingCombatantInfo.h','''  void SetAttackerProngAsBlocked(const CThingCreatureBase& attacker, CAttackingCombatantInfo& attacker_info);   // 0x006E9200
''','''  void SetAttackerProngAsBlocked(const CThingCreatureBase& attacker, CAttackingCombatantInfo& attacker_info);   // 0x006E9200
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_WHEEL
  // Ego_r.pdb / FableWin.pdb ?GetWheelRadius@CCombatWheel@CDefendingCombatantInfo@@QBEMXZ, inline in retail (0x006E9680 expands it).
  float GetWheelRadius() const { return GetRingRadius(CombatRings.size() - 1); }
#endif
''')
cut('006e9d10','struct CCombatRing;\n','struct CCombatantInfo','')
W1='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_NONE
'''
t,n=rd(path('006e84a0')); i=t.index('template<class T> struct CRetailVector'); 
t=t[:i]+'''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATWHEEL_RINGQUERIES
#include "stlport/fable_map.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CDefendingCombatantInfo.h"

bool CDefendingCombatantInfo::CCombatWheel::IsCombatRingOuterRing(const CCombatTypeDef& def, long ring) const
{
    if ((unsigned long)ring < CombatRings.size())
        return CombatRings[ring].Index >= def.DefenderWheelOuterRingStartIndex ? true : false;
    return false;
}
'''
L=t.split('\n'); L=[x for x in L if not x.startswith('// Plan phase 5')]
L[0]='// CDefendingCombatantInfo::CCombatWheel::IsCombatRingOuterRing(const CCombatTypeDef&, long) const -- is the indexed ring at or beyond the def\'s outer-ring start index'
L.insert(1,'// Leaf: ?IsCombatRingOuterRing@CCombatWheel@CDefendingCombatantInfo@@QBE_NABVCCombatTypeDef@@J@Z   (Ego_r.pdb, FableWin.pdb)')
wr(path('006e84a0'),'\n'.join(L),n)
