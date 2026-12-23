import re
"""pre.py: corrections of single rows that must come before plan.py's rules: a member that the row's model names or types differently from retail
(old text, new text, how often; every one must be found exactly that often)."""
AB = [('MsgIsHitBySpecialAbilityFrom(long ability,', 'MsgIsHitBySpecialAbilityFrom(EHeroAbility ability,', 1), ('MsgIsHitBySpecialAbilityFrom(14,', 'MsgIsHitBySpecialAbilityFrom((EHeroAbility)14,', 1)]
SL = [('    virtual void t001(); SLOTS_2_74\n    virtual bool IsAlive() const { return', '    virtual bool IsAlive() const { return', 1)]
VT = [('template <class T> struct vector {', 'template <class T> class allocator;\ntemplate <class T, class A = allocator<T> > class vector { public:', 1), ('MsgGetThingsKilled(std::vector<unsigned long>& killed) const', 'MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >& killed) const', 1), ('AddScreenMessage(text, 0)', 'AddScreenMessage(text, (ETextGroupSelectionMethod)0)', 1)]
def RT(s, o):
    """the row's second view of CScriptThing (CScriptThingRuntime) becomes CScriptThing itself; the unused shared include and its size assert go"""
    s = re.sub(r'(?m)^#include "engine/CScriptThing.h".*\r?\n', '', s); s = re.sub(r'(?m)^#if defined\(_MSC_VER\)\r?\nFABLE_STATIC_ASSERT\(sizeof\(CScriptThingRuntime\) == sizeof\(CScriptThing\)\);\r?\n#endif\r?\n', '', s)
    s = re.sub(r'(?m)^FABLE_STATIC_ASSERT\(sizeof\(CScriptThingRuntime\) == sizeof\(CScriptThing\)\);\r?\n', '', s)
    h, k = s.split('struct CScriptThingRuntime {', 1); h = re.sub(r'(?m)^class CScriptThing;.*\r?\n', '', h)
    s = h + 'class CScriptThing { public:' + re.sub(r'\bCScriptThingRuntime\b', 'CScriptThing', k)
    if 'CCharStringCmp' in s:
        s = s.replace('virtual CCharStringCmp GetDefName() const;', 'virtual CCharString GetDefName() const;').replace('CCharStringCmp defName = Thing.GetDefName();', 'CCharString defName = Thing.GetDefName();'); s = re.sub(r'\bdefName != ', 'static_cast<CCharStringCmp&>(defName) != ', s)
    return s
TR = [('    virtual void TransferIn(CPersistContext& context, CStringParser& parser) = 0;\n    virtual void TransferOut(CPersistContext& context, CCharString& text) = 0;\n', '    virtual void TransferOut(CPersistContext& context, CCharString& text) = 0;\n    virtual void TransferIn(CPersistContext& context, CStringParser& parser) = 0;\n', 1)]
MV = {'00ce15e0', '00d22880', '00d29db0', '00d2a180', '00d732f0', '00deb000', '00e292c0', '00e96660', '00eb10c0', '00eb15c0', '00eb19c0', '00eb23e0', '00eb3740', '00eb4f80', '00efc500'}
def MVF(s):
    """slot 1 of the movie base is the inherited CBaseObject::Validate, not a stand-in of its own"""
    s, n = re.subn(r'(?m)^[ \t]*virtual void m001\(\);.*\r?\n', '', s, 1); assert n == 1
    s, n = re.subn(r'virtual void b000\(\);', 'virtual void b000(); virtual void Validate() const;', s, 1); assert n == 1
    return s
RTR = {'00d167c0', '00d16bb0', '00d16dc0', '00e38f80', '00f08a30', '00f08c30'}
PRE = {
 '00e1df60': TR, '00e38dd0': TR,
 '00d9f270': AB, '00ee1e40': AB, '00e1c580': AB, '00f09cd0': SL, '00f0ef60': SL, '00ef5200': VT,
 '00896120': [('GetThing()', 'GetPThing()', -1), ('IsValid()', 'IsAlive()', -1)],
 '00da4e30': [('virtual float GetHeading() const { return PImp.Data == 0 ? 0.0f : PImp.Data->GetHeading(); }', 'virtual float GetAngleXY() const { CScriptThingImp* imp = PImp.Data; if (imp == 0) return 0.0f; float angle = imp->GetHeading(); return angle; }', 1), ('barrier1.GetHeading()', 'barrier1.GetAngleXY()', 1), ('barrier2.GetHeading()', 'barrier2.GetAngleXY()', 1)],
 '00d71b30': [('virtual const CCharString& GetDataString() const { return !PImp.Data', 'const CCharString& DataStringInline() const { return !PImp.Data', 1), ('exitPoint.GetDataString()', 'exitPoint.DataStringInline()', 1)],
 '00ed54d0': [('inline bool CScriptThing::IsAlive() const { return PImp.Data && PImp.Data->IsAlive(); }', 'inline bool CScriptThing::IsAlive() const { const CScriptThingImpl* imp = PImp.Data; return imp != 0 && imp->IsAlive(); }', 1)],
 '008d4740': [('#define FABLE_RETAIL_CGAMESCRIPTTHING\n', '#define FABLE_RETAIL_CGAMESCRIPTTHING\n#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS\n', 1)],
}
def pre(o, s):
    nl = '\r\n' if '\r\n' in s else '\n'; log = []
    for a, b, n in PRE.get(o, ()):
        a = a.replace('\n', nl); b = b.replace('\n', nl); k = s.count(a); assert k == n or n < 0 and k, (o, a, k); s = s.replace(a, b); log.append(('H correction', '', a.strip() + ' -> ' + b.strip(), '', -1, ''))
    if o in RTR: s = RT(s, o); log.append(('H correction', '', 'CScriptThingRuntime -> CScriptThing', '', -1, ''))
    if o in MV: s = MVF(s); log.append(('H correction', '', 'virtual void m001(); -> CBaseObject: virtual void Validate() const;', '', -1, ''))
    return s, log
