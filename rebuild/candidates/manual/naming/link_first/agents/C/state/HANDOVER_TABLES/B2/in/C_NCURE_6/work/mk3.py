exec(open('SCRATCH/lanes/CB3/nc6/mk1.py').read().split('# 0065c2d0')[0])
w('0079a610','''// CTCSummonSpell::GetResetCreatureManaCost() const -- the mana cost of resetting the summoned creature, from the spell's definition
// Leaf: ?GetResetCreatureManaCost@CTCSummonSpell@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079A610.
'''+D('CCHARSTRING CCLASS DEF_CLASS_BASE CDEFSTRINGTABLE CTCBASE CTHING CINTELLIGENTPOINTER CTCSUMMONSPELL CTCSUMMONSPELL_MINION')+inc('fable_string.h stlport/fable_containers.h engine/ETCInterfaceType.h engine/CThing.h engine/CTCBase.h engine/CSpecialAbilitiesSummonSpellDef.h engine/CTCSummonSpell.h')+'''
long CTCSummonSpell::GetResetCreatureManaCost() const
{
    return PDef->ResetCreatureManaCost;
}
''')
w('007e2780','''// CTCFineDialogue::Reset() -- the player gets the chance to pay the fine again
// Leaf: ?Reset@CTCFineDialogue@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E2780.
'''+D('CTCFINEDIALOGUE_RESET')+inc('engine/CTCFineDialogue.h')+'''
void CTCFineDialogue::Reset()
{
    GivePlayerChanceToPayFine = true;
}
''')
w('00896120','''// CGameScriptInterface::TryToRespawnDefNamed(const CScriptThing& village, const CCharString& def_name, const C3DVector& position) const -- asks the village component of the script thing to respawn the named def; the script thing of the respawned creature, else an empty script thing
// Leaf: ?TryToRespawnDefNamed@CGameScriptInterface@@UBE?AVCScriptThing@@ABV2@ABVCCharString@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00896120, length 143 bytes.
// Callees: CScriptThing::GetPThing (virtual slot 11, +0x2c), CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (inside the inline CThing::GetTC),
//   CTCVillage::TryToRespawnDefNamed 0x0065B349, CThing::GetScriptThing 0x004C7E50 (into the hidden result), CBaseClass::CBaseClass 0x0099A2D0 and the
//   CScriptThing class table 0x01238C8C (the inline default constructor of the empty script thing).
'''+D('NSCRIPT CSCRIPTTHING_INLINE_DTOR CTHING CTHING_STATEACCESS CTHING_GETTC_EXPANDED IS_THING_ALIVE CTCBASE CTCVILLAGE CTCVILLAGE_TCI CTCVILLAGE_TRYTORESPAWNDEFNAMED CINTELLIGENTPOINTER CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE')+inc('engine/CGameScriptInterface.h engine/CCountedPointer.h engine/CScriptThing.h engine/CThing.h engine/CThingAICreature.h engine/ThingAlive.h engine/CTCVillage.h')+'''inline CScriptThing::CScriptThing() { }

CScriptThing CGameScriptInterface::TryToRespawnDefNamed(const CScriptThing& village, const CCharString& def_name, const C3DVector& position) const
{
    CThing* thing = village.GetPThing();
    if (IS_THING_ALIVE(thing)) {
        CTCVillage* village_tc;
        if (thing->GetTC(&village_tc)) {
            CThing* creature = village_tc->TryToRespawnDefNamed(def_name, position);
            if (creature)
                return creature->GetScriptThing();
        }
    }
    return CScriptThing();
}
''')
t=open(I+'00642a30.cpp').read();h=t[:t.index('// Layout:')]
w('00642a30',h+'// Layout: the shared engine/CMinimapData.h.\n'+D('MINIMAP_THEME_GRID_PASS31 CMINIMAPDATA_CTOR_DECL CMINIMAPDATA_DTOR_DECL CSURFACE CSURFACE_COPYFROMMEMORY CTEXTURE CPIXELFORMAT CMAINGAMECOMPONENT DEF_CLASS_BASE CCHARSTRING CTCBASE')+inc('engine/CMinimapData.h')+'''
CMinimapData::CMinimapData()
    : MaxMinimapThemeColours(0)
{
}
''')
t=open(N+'hsrc/008bc1a0.cpp').read();b=t[t.index('void CCreatureAction_CastWillRaiseDeadSpell::PerformAction()'):]
b=b.replace('creature->GetInterface(&enemy, TC_ENEMY)','creature->GetTC(&enemy)').replace('creature->GetInterface(&morph, TC_RANDOM_APPEARANCE_MORPH)','creature->GetTC(TCI_APPEARANCE_MORPH, &morph)').rstrip()+'\n'
w('008bc1a0','''// CCreatureAction_CastWillRaiseDeadSpell::PerformAction() -- raise an undead soldier: collect the valid positions within
//   3 m of the caster (NCreatureHiding::GetValidPositions), keep those outside the caster's radius + 0.3, pick one at
//   random, create CREATURE_OK_UNDEAD_SOLDIER_SWORD there for the caster's player (FACTION_HERO, the undead-servant brain,
//   full health = Health, the appearance seed), start its rise-up action and publish it through PUndeadFollower
// Leaf: ?PerformAction@CCreatureAction_CastWillRaiseDeadSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BC1A0, 1083 bytes, virtual PerformAction (vtable 0x0127D41C), plain `ret`.
// Shape: `long i < positions.size()` (retail's unsigned jb / je on a signed index); the delta is a C3DVector with X and Y only.
'''+D('CCHARSTRING CCLASS DEF_CLASS_BASE CDEFINITIONMANAGER CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY CDEFPOINTER_SETDYNAMICCAST_REREAD CRESOURCELIST CGAMEDEFINITIONMANAGER CTCBASE CTHING CTHING_GETTC_EXPANDED CTHING_STATEACCESS CTHING_ORIGINAL_VTABLE CINTELLIGENTPOINTER CINTELLIGENTPOINTER_CTOR CINTELLIGENTPOINTER_ASSIGN CTHINGPHYSICAL CTHINGPHYSICAL_HEALTHMODIFIERS CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CTHINGAICREATURE_SETNEWBRAIN CTHINGAICREATUREINIT_CTOR_BODY CTCENEMY_QUERIES CTCRANDOMAPPEARANCEMORPH_SETAPPEARANCESEED CTCAPPEARANCEMORPHBASE CTCAPPEARANCEMORPHBASE_MESHMORPHSET STLP_VECTOR STLP_VECTOR_C CENGINETEXTUREMORPHSET STLP_SET CTCPHYSICSBASE C3DVECTOR C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23 QUICK_MENU_PAIR_ALLOCATE_PASS27 GAMEOBJECT_VECTOR_POD_GROW STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22 STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26 CWORLD CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS CCREATUREACTIONBASE_ACCESSORS CCREATUREACTIONBASE_PEEKTHINGSEARCHTOOLS DAMAGE_ACTION_PASS29')+inc('fable_string.h stlport/fable_containers.h stlport/fable_map.h engine/C3DVector.h engine/CThing.h engine/CTCBase.h engine/CIntelligentPointer.h engine/CThingCreatureBase.h engine/CThingAICreature.h engine/CThingAICreatureInit.h engine/CDefClassBase.h engine/CDefPointer.h engine/CParentDefClassBase.h engine/CBrainDef.h engine/CGameDefinitionManager.h engine/CWorld.h engine/CTCPhysicsBase.h engine/CTCEnemy.h engine/CTCRandomAppearanceMorph.h engine/GFRandom.h engine/NCreatureHiding.h engine/CCreatureActionBase.h engine/CCombatActionBase.h engine/CCreatureAction_RiseUp.h')+'''
// vector<long>::reserve 0x00660684 and its _M_allocate_and_copy 0x00660213 are size code in Fable.exe, this unit is speed code: the text of the shared
// header as explicit specialisations, compiled here in size mode and visible, so that VC7.1 sees that the vector is not kept.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> template<> inline long* vector<long>::_M_allocate_and_copy<long*>(size_type n, long* first, long* last)   // 0x00660213
{
    long* result = this->_M_end_of_storage.allocate(n);
    __copy_trivial(first, last, result);
    return result;
}
template<> inline void vector<long>::reserve(size_type n)
{
    if (capacity() < n) {
        const size_type old_size = size();
        long* tmp;
        if (this->_M_start) {
            tmp = _M_allocate_and_copy(n, this->_M_start, this->_M_finish);
            _M_clear();
        } else {
            tmp = this->_M_end_of_storage.allocate(n);
        }
        _M_set(tmp, tmp + old_size, tmp + n);
    }
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

// No shared header has this class; members of Ego_r.pdb.
class CCreatureAction_CastWillRaiseDeadSpell : public CCombatActionBase {
public:
    virtual void PerformAction();
    virtual CCreatureActionBase* Clone() const;
private:
    CIntelligentPointer<CThing>* PUndeadFollower;        // +0x114
    long Health;                                         // +0x118
    unsigned long AppearanceSeed;                        // +0x11C
};

'''+b)
