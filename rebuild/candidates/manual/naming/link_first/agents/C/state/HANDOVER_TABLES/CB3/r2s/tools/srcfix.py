"""srcfix.py: small hand edits of four rows before rowfix2 rewrites their classes"""
import re
def f(o,t):
    if o=='0055a9c0': t=t.replace(', PositionBeforeDrag()',', PositionBeforeDrag(0.0f, 0.0f)')
    if o in('0055bc30','0055ba20'): t=re.sub(r'\bIComponentA\s*\*','CObserver*',t).replace('class CManager {','class CObserver;\nclass CManager {').replace('struct CManager {','class CObserver;\nstruct CManager {')
    if o=='00545720': t=re.sub(r'#define V\(n\).*?#undef V\n','',t,flags=re.S)
    if o=='0055bc30': t=t.replace('GetComponentType','GetType')
    if o=='00545720':
        t=re.sub(r'struct CRefCounted \{.*?\n\};\nstruct CDefVirtual \{.*?\n\};\n','',t,flags=re.S)
        t=re.sub(r'struct CSpellContainerDef : .*?\n\};\n','struct CSpellContainerDef {\n    unsigned char _def[0x142];\n    C2DVector     PositionOffset;                // +0x142 (packed def)\n};\n',t,flags=re.S)
        t=re.sub(r'struct CDefPointer \{.*?\n\};\n','',t,flags=re.S)
        t=re.sub(r'    virtual CDefPointer GetDef\(\);[^\n]*\n','',t).replace('CDefPointer def = GetDef();','CDefPointer<const CUIDef> def = LoadAndReturnDef();').replace('def->PositionOffset','((const CSpellContainerDef*)def.operator->())->PositionOffset')
        t='#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_C2DVECTOR\n#define FABLE_RETAIL_C2DBOXF\n#define FABLE_RETAIL_CUIDEF\n#include "engine/CDefPointer.h"\n#include "engine/NUISystem_CUIDef.h"\n'+t
    return t
# the row's model stands under another class's name (retail's table says which class it is)
REN={'0093afc0':[('CCreatureAction_StandUp','CCreatureAction_GetUpFromSitting')],'0096ff10':[('CCreatureAction_SummonerChargeInto','CCreatureAction_SummonerCharge')]}
