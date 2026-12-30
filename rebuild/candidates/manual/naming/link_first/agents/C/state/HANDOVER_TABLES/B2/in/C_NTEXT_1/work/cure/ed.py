import re
W=lambda f,t:open(f,'w',newline='').write(t)
t=open('v/004dce88.cpp').read()
i=t.index('// No shared header has'); j=t.index('// Fidelity: scaffolding')
t=t[:i]+'''// Both classes: engine/CTCSoundAtmosphere.h, 0x14 and 0x1C bytes. The helper at the end makes one object.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCSoundAtmosphere.h"
#pragma optimize("s", on)

'''+t[j:]; W('cure/004dce88.cpp',t)
t=open('v/00518850.cpp').read()
t=re.sub(r'class CThingFilter_InArea \{.*?\n\};\n','',t,flags=re.S).replace('#include "engine/CFilter_Bind3.h"\n','#include "engine/CThingFilter_InArea.h"\n#include "engine/CFilter_Bind3.h"\n'); W('cure/00518850.cpp',t)
t=open('v/006edc50.cpp').read()
i=t.index('inline void CombatTrace'); j=t.index('void CCombatManager::RegisterCombatant')
t=t[:i]+t[j:]
t=t.replace('''GetDefNameString(attacker);''','attacker.GetDefName();').replace('GetDefNameString(attacked);','attacked.GetDefName();').replace('CombatTrace(attacker','DisplayCombatTrace(attacker').replace('CWorld::GetFrameAsString()','GetWorld().GetFrameAsString()')
t=re.sub(r'Combatants\.find.*','GetCombatantInfo(attacked), true);',t)
t=t.replace('#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERCOMBATANT\n','#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERCOMBATANT\n#define FABLE_RETAIL_CCOMBATMANAGER_SETUPPLACEMENTWHEEL\n#define FABLE_RETAIL_CCOMBATMANAGER_ISDEFENDERDUEFORATTACK\n#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32\n')
W('cure/006edc50.cpp',t)
t=open('v/00703590.cpp').read().replace('g_ShowWeaponTrails','GDrawWeaponTrails'); W('cure/00703590.cpp',t)
