"""hd.py: cuts the shared headers of the kit from HEAD (ht) and puts the opt-in blocks in; each edit must hit exactly once"""
import re,os
B='$S/lanes/CD2/'; I=B+'ht/rebuild/include/engine/'; O=B+'d6/hdr/engine/'
def ed(h,*e):
    t=open(I+h).read()
    t=re.sub(r'^FABLE_STATIC_ASSERT\(',lambda m:'FABLE_STATIC_ASSERT_AT(%d, '%(t.count('\n',0,m.start())+1),t,flags=re.M)
    for a,b in e: assert t.count(a)==1,(h,a,t.count(a)); t=t.replace(a,b)
    open(O+h,'w').write(t)
W='    // Opt-in of the row that stores the class table 0x%s: every virtual function as FableWin.pdb lists it for the class, and the constructor.\n'
ed('CTCCameraPointBuilding.h',('public:\n    virtual ECameraPointType','public:\n#ifdef FABLE_RETAIL_VT_CTCCAMERAPOINTBUILDING\n'+W%'0123ECBC'+'''    // Needs FABLE_RETAIL_VT_CTCCAMERAPOINT (the whole list of the base).
    CTCCameraPointBuilding(CThing& thing);                               // 0x004D8193
    virtual CCharString GetClassTypeName() const;
    virtual void OnSerialseLeaf(CPersistContext&);
    virtual bool Validate(CCharString&) const;                           // slot 17 0x0075D9A0
#endif
    virtual ECameraPointType'''))
ed('CTCInventoryItem.h',('class CTCInventoryItem : public CTCBase {\npublic:\n','class CTCInventoryItem : public CTCBase {\npublic:\n#ifdef FABLE_RETAIL_VT_CTCINVENTORYITEM\n'+W%'01240004'+'''    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();                                  // 0x005D9380
    virtual void OnInitialActivate();
    virtual void OnDie();
    virtual bool IsComponentSerialisable() const;             // 0x004DAEE6
    virtual void OnSerialise(CPersistContext&, bool);         // 0x005D9BF0
    CTCInventoryItem(CThing& owner);                          // 0x004DAEA9
#endif
'''))
ed('CTCDRegionExit.h',('public:\n    static ETCInterfaceType __fastcall StatGetInterfaceType()','public:\n#ifdef FABLE_RETAIL_VT_CTCDREGIONEXIT\n'+W%'0126AB54'+'''    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual ~CTCDRegionExit();                                           // 0x007795A0
    virtual void CreateAdditionalTCs();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext&, bool);
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    CTCDRegionExit(CThing& thing);                                       // 0x00778FA0
#endif
    static ETCInterfaceType __fastcall StatGetInterfaceType()'''))
ed('CTCDExplosion.h',('class CTCDExplosion : public CTCDriverBase {\n','class CTCDExplosion : public CTCDriverBase {\n#ifdef FABLE_RETAIL_VT_CTCDEXPLOSION\npublic:\n'+W%'01242A54'+'''    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnKill();
    CTCDExplosion(CThing& parent);                       // 0x004E30E7
#endif
'''))
ed('CTCDExplosiveTrail.h',('public:\n    virtual void FrameUpdate();\n','public:\n#ifdef FABLE_RETAIL_VT_CTCDEXPLOSIVETRAIL\n'+W%'01242B4C'+'''    virtual ~CTCDExplosiveTrail();                       // 0x004E4045, a call in the deleting destructor
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    CTCDExplosiveTrail(CThing& owner);                   // 0x004E3401
#endif
    virtual void FrameUpdate();
'''))
t=open(I+'CTCDHeroSuit.h').read()
open(O+'CTCDHeroSuit.h','w').write(t+'''#if defined(FABLE_RETAIL_VT_CTCDHEROSUIT) && !defined(FABLE_ENGINE_CTCDHEROSUIT_PASS33_H)
#define FABLE_ENGINE_CTCDHEROSUIT_PASS33_H
// Opt-in of the row that stores the class table 0x01242004: members by Ego_r.pdb, every virtual function as FableWin.pdb lists it for the
// class, and the constructor. Needs FABLE_RETAIL_VT_CTCDRIVERBASE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_compiler.h"
#include "engine/CTCDriverBase.h"
#include "engine/CDefPointer.h"
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_containers.h"
class CHeroSuitDef;
class CTCDHeroSuit : public CTCDriverBase {
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void OnCreate();
    CTCDHeroSuit(CThing& parent);                            // 0x004E079C
private:
    CDefPointer<const CHeroSuitDef> PDef;                    // +0x0c
    std::vector<std::pair<EClothingSuitPart, bool> > SuitParts;   // +0x10
};
#endif
''')
ed('CTCCameraPointScriptedSpline.h',('class CTCCameraPointScriptedSpline : public CTCCameraPointDefinitionBase {\npublic:\n','class CTCCameraPointScriptedSpline : public CTCCameraPointDefinitionBase {\npublic:\n#ifdef FABLE_RETAIL_VT_CTCCAMERAPOINTSCRIPTEDSPLINE\n'+W%'0126A0BC'+'''    // Needs FABLE_RETAIL_VT_CTCCAMERAPOINT and FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST.
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual bool HasFrameUpdate() const;
    virtual void OnSerialseLeaf(CPersistContext&);
    virtual bool IsLeafCriteriaMet();
    virtual void OnInitialActivate();
    CTCCameraPointScriptedSpline(CThing& thing);             // 0x0075DD10
#endif
'''))
ed('CTCRegionDisplay.h',('    void SetCurrentAreaName(const CCharString&, float, bool, bool, bool);\n','''#ifdef FABLE_RETAIL_CTCREGIONDISPLAY_FINISHSHOWINGREGIONNAME
    // Opt-in (row 0x007795A0 CTCDRegionExit::~CTCDRegionExit): FableWin.pdb ?FinishShowingRegionName@CTCRegionDisplay@@QAEXXZ. Declaration only.
    void FinishShowingRegionName();                                     // 0x00639930
#endif
    void SetCurrentAreaName(const CCharString&, float, bool, bool, bool);
'''))
def vl(r,skip=()):      # the virtual list of the class as the draft of the row has it (from the FableWin.pdb class record), without what the header always declares
    t=open(B+'d6/src0/'+r+'.cpp').read(); t=t[t.rindex('\nclass CTCInventory'):]; o=[]
    for l in t.split('\n'):
        s=l.strip()
        if s.startswith('virtual') and not any(k in s for k in skip): o.append('    '+s)
        if s.startswith('CTCInventory') and s.endswith('(CThing& thing);'): break
    return '\n'.join(o)+'\n'
def full(l): return next(x for x in T.split('\n') if x.startswith(l))+'\n'          # the whole source line that starts so (first hit: the opt-in class)
def alt(ls,new): old=''.join(full(l) for l in ls); return (old,'#ifdef '+sw+'\n'+new+'#else\n'+old+'#endif\n')
def ed1(h,*e):          # as ed, but the first hit counts (the default branch of the header repeats the members)
    t=re.sub(r'^FABLE_STATIC_ASSERT\(',lambda m:'FABLE_STATIC_ASSERT_AT(%d, '%(T.count('\n',0,m.start())+1),T,flags=re.M)
    for a,b in e: assert a in t,(h,a); t=t.replace(a,b,1)
    open(O+h,'w').write(t)
V=lambda ind,t,*n: ''.join(ind+'std::vector<%s> %s;\n'%(t,x) for x in n)
B2='public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {\n'
h='CTCInventoryExperience.h'; T=open(I+h).read(); sw='FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE'; c='class CTCInventoryExperience : '+B2+'public:\n'
H6=['ExperiencePrimitiveHandles','ExperienceStrengthPrimitiveHandles','ExperienceSkillPrimitiveHandles','ExperienceWeaponMagicPrimitiveHandles','ExperienceAbilityMagicPrimitiveHandles','ExperiencePureMagicPrimitiveHandles']
S3=['ExperienceSpendValuesPool','ExperienceSpendValuesStats','ExperienceSpendValuesAbility']; u='    unsigned char '
ed1(h,(c,c+'#ifdef '+sw+'\n'+W%'0124F11C'+'    // Needs FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO and _SPENDEVENT.\n'+vl('0057832d')+'    CTCInventoryExperience(CThing& thing);                   // 0x0057832D\n#endif\n'),
 ('#ifndef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VIRTUALS\n    virtual void OpenInventoryInternalPC(bool);','#if !defined(FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VIRTUALS) && !defined('+sw+')\n    virtual void OpenInventoryInternalPC(bool);'),
 alt([u+n for n in H6],V('    ','CEnginePrimitiveHandle',*H6)),alt([u+n for n in S3],V('    ','ExperienceSpendInfo',*S3)))
h='CTCInventoryMap.h'; T=open(I+h).read(); sw='FABLE_RETAIL_VT_CTCINVENTORYMAP'; c='class CTCInventoryMap : '+B2
M4=['MapScreenPrimitiveHandles','MapScreenQuestPrimitiveHandles','MapScreenTeleportPrimitiveHandles','MapScreenHousePrimitiveHandles']
ed1(h,(c,c+'#ifdef '+sw+'\npublic:\n'+W%'01257A9C'+'    // Needs FABLE_RETAIL_CTCINVENTORYMAP_LOGBOOK and _MAPMEMBERS.\n'+vl('00606d20',('OnSerialise',))+'    CTCInventoryMap(CThing& thing);                          // 0x00606D20\nprivate:\n#endif\n'),
 alt([' unsigned char MapScreenPrimitiveHandles',' unsigned char MapScreenTeleportPrimitiveHandles'],V(' ','CEnginePrimitiveHandle',*M4)),
 alt([' unsigned char ActiveRegionQuestPositions[12],'],V(' ','C2DCoordI','ActiveRegionQuestPositions','ActiveRegionTeleportPositions','ActiveRegionHousePositions')),
 alt([' unsigned char TeleportRegions[12];'],V(' ','long','TeleportRegions')))
h='CTCInventoryQuests.h'; T=open(I+h).read(); sw='FABLE_RETAIL_VT_CTCINVENTORYQUESTS'; c='class CTCInventoryQuests : '+B2+'public:\n'
ed1(h,(c,c+'#ifdef '+sw+'\n'+W%'012585B4'+'    // Needs FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS and _QUESTLIST.\n'+vl('0061a420',('OnCreate',))+'    CTCInventoryQuests(CThing& thing);                       // 0x0061A420\n#endif\n'))
ed('CTCShapeManager.h',('    bool IsPosInAnyShape(const C3DVector&) const;\n',"""    bool IsPosInAnyShape(const C3DVector&) const;
#ifdef FABLE_RETAIL_CTCSHAPEMANAGER_ISACTIVATED
    // Opt-in (row 0x0075D8F0): FableWin.pdb ?IsActivated@CTCShapeManager@@QBE_NXZ, inline in retail (the row reads the byte at +0x1c in place).
    bool IsActivated() const { return Activated; }
#endif
"""))
ed1x='NGraphicAppearance_CTCGraphicAppearance.h'
ed(ed1x,('class CTCGraphicAppearance : public CTCBase {\n','''class CTCGraphicAppearance : public CTCBase {
#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
    // Opt-in (row 0x0077C3E0): FableWin.pdb ?RegisterComponent@CTCGraphicAppearance@NGraphicAppearance@@QAEXAAVCAGraphicAppearanceComponent@2@@Z. Declaration only; its counterpart is under FABLE_RETAIL_CTCGRAPHICAPPEARANCE.
public:
    void RegisterComponent(CAGraphicAppearanceComponent& component);     // 0x004BD390
private:
#endif
'''))
def impl(h,c,sw,g,home):
    ed(h,(' virtual ~%s();\n'%c,'#ifndef %s\n virtual ~%s();\n#else\n // Opt-in (row 0x%s, the deleting destructor): no user-declared destructor. Retail\'s deleting destructor calls %s, so the class has only the compiler-generated one.\n#endif\n'%(sw,c,g,home)))
impl('CTCDInternalMarker.h','CTCDInternalMarker','FABLE_RETAIL_CTCDINTERNALMARKER_IMPLICIT_DTOR','004D85E3','~CTCBase 0x00686830')
impl('CTCCreatureGroupTag.h','CTCCreatureGroupTag','FABLE_RETAIL_CTCCREATUREGROUPTAG_IMPLICIT_DTOR','004E764A','~CTCCreatureGroup 0x004E5C71')
