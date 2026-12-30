from newtext import *
from ed import ed
S0='w/C_ONE_02'
def e(a,*s): ed(S0,a,*s,base='stage')
def d(*L): return ''.join('#define FABLE_RETAIL_%s\n'%x for q in L for x in q.split())
def i(*L): return ''.join('#include "%s"\n'%(x if '/' in x or x.startswith('fable') or x.startswith('rebuild') else 'engine/%s.h'%x) for q in L for x in q.split())
e('00664c60',('#define FABLE_RETAIL_CTCENTITYEVENTS\n','#include "engine/ETCInterfaceType.h"\n#define FABLE_RETAIL_CTCENTITYEVENTS\n'))
e('0091e700',('#define FABLE_RETAIL_CTCENTITYEVENTS\n','#include "engine/ETCInterfaceType.h"\n#define FABLE_RETAIL_CTCENTITYEVENTS\n'))
e('00675be0',('FABLE_RETAIL_CPERSISTTRAITS_CREATURE_FULL_TYPES_PASS22','FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_CTOR_ONE'))
e('006e8790',('#include "engine/C3DVector.h"\n',d('BASE_OBJECT CCHARSTRING CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE')+i('CThingCreatureBase C3DVector')))
for a,t in(('0072d510','std::list_T_0072d510::~list()'),('0072d910','std::list_T_0072d910::~list()')):
    R(a,'''std::list_T_%s::~list_T_%s() -- STLport list destructor: clear the nodes (_List_base<CTCSpecialAbilities::CUndeadFollower>::clear @ 0x0072D4D0) then free the sentinel node
Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 25 bytes.
The class of the destructor is not identified; its name is descriptive.'''%(a,a,a.upper()),d('CTCBASE STLP_LIST STLP_LIST_CLEAR_OUTOFLINE CTCSPECIALABILITIES_FULL CTCSPECIALABILITIES_CUNDEADFOLLOWER_ONE')+i('fable_string.h CTCSpecialAbilities')+'''extern "C" void __cdecl free(void*);

namespace std {
struct list_T_%s {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_%s();
};
}

std::list_T_%s::~list_T_%s()
{
    reinterpret_cast<std::_List_base<CTCSpecialAbilities::CUndeadFollower, std::allocator<CTCSpecialAbilities::CUndeadFollower> >*>(this)->clear();   // 0x0072D4D0
    if (_M_node)
        free(_M_node);
}
'''%(a,a,a,a))
R('00765d40','''CTCObjectAugmentations::StopCombatAugEffect() -- the strike action of the running combat effect is over
Retail: Fable.exe (TLC, VC7.1) function @ 0x00765D40. InStrikeAction is the byte at +0x64.''',d('AUGMENTATION_PARTICLES BASE_OBJECT CCLASS CCHARSTRING CRESOURCELIST CDEFINITIONMANAGER DEF_CLASS_BASE CDEFSTRINGTABLE CARRAY STLP_TREE_CONSTFIND_TEMPLATE_BODY CTHING CTHING_STATEACCESS CTCBASE CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN CINTELLIGENTPOINTER_COPY CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN')+i('CThing CTCObjectAugmentations CMainGameComponent')+'''
void CTCObjectAugmentations::StopCombatAugEffect()
{
    InStrikeAction = false;
}
''')
R('00786e40','''std::__uninitialized_copy over CTCSkeletalMorph::CSkeletalMorph { long ID; CCharString Name; float Strength; } (12 bytes)
Retail: Fable.exe (TLC, VC7.1) function @ 0x00786E40, length 60 bytes, `ret 8`.
Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30, inside the expanded element copy.
Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).''',d('CCHARSTRING CTCBASE CTCSKELETALMORPH_ELEMENT')+i('CTCSkeletalMorph')+'''
template CTCSkeletalMorph::CSkeletalMorph* FABLE_FASTCALL std::__uninitialized_copy(const CTCSkeletalMorph::CSkeletalMorph*, const CTCSkeletalMorph::CSkeletalMorph*,
    CTCSkeletalMorph::CSkeletalMorph*, const std::__false_type&);
''')
R('00787c23','''CTCTrapBase::IsClosed() const -- the trap opener is not active
Retail: Fable.exe (TLC, VC7.1) function @ 0x00787C23. TrapOpener.Active is the byte at +0x38.''','#pragma optimize("s",on)\n'+d('DEF_CLASS_BASE CTCTRAPBASE')+i('ETCInterfaceType CTCTrapBase')+'''
bool CTCTrapBase::IsClosed() const
{
    return !TrapOpener.Active;
}
''')
R('0078ab20','''CCreatureAction_HeroLoadRangedWeapon::~CCreatureAction_HeroLoadRangedWeapon() -- the compiler's own destructor: PAmmo (+0xb0) and PRangedWeapon (+0xa8), then the base by tail call
Retail: Fable.exe (TLC, VC7.1) function @ 0x0078AB20, length 33 bytes. No class table is stored: retail declares no destructor.
Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice), CCreatureActionBase::~CCreatureActionBase @ 0x00693EF0.
The function below is only here to make the compiler write the destructor out.''',d('CCHARSTRING BASE_OBJECT CCREATUREACTIONBASE CINTELLIGENTPOINTER CREATURE_ACTION_COPY_LIFETIME CCREATUREACTION_HEROLOADRANGEDWEAPON_CLASS')+i('CCreatureAction_HeroLoadRangedWeapon')+'''
void DestroyHeroLoadRangedWeapon_0078ab20(CCreatureAction_HeroLoadRangedWeapon* p)
{
    p->CCreatureAction_HeroLoadRangedWeapon::~CCreatureAction_HeroLoadRangedWeapon();
}
''')
BZ=d('CCHARSTRING CTCBERSERK_HIT_EFFECT CTCBASE CINTELLIGENTPOINTER CTHING')
R('0078be70','''CTCBerserk::GetSuperRumble(float& level, float& smoothness, float& attack, float& decay) const -- the rumble values with the def's release deltas added
Retail: Fable.exe (TLC, VC7.1) function @ 0x0078BE70, length 75 bytes (+ int3 padding).
Shape: `def->x + member` loads the def value first; PDef is re-read for every output because the store through each float reference may alias it.''',BZ+d('CTCBERSERK_CANBERSERKBLOCK CTCBERSERK_GETSUPERRUMBLE_ONE')+i('CThing CTCBerserk CSpecialAbilitiesBerserkDef')+'''
void CTCBerserk::GetSuperRumble(float& level, float& smoothness, float& attack, float& decay) const
{
    level = PDef->RumbleReleaseLevelDelta + RumbleLevel;
    smoothness = PDef->RumbleReleaseSmoothnessDelta + RumbleSmoothness;
    attack = PDef->RumbleReleaseAttackDelta + RumbleAttack;
    decay = PDef->RumbleReleaseDecayDelta + RumbleDecay;
}
''')
R('0078bec0','''CTCBerserk::IncreaseBerserkDamageToMeMultiplier() -- one more hit: the def's addition per hit goes onto the damage-to-enemy multiplier
Retail: Fable.exe (TLC, VC7.1) function @ 0x0078BEC0, length 16 bytes.
Name: both PDBs have only this one Increase.. member, and Ego_r has it at the same place of the class (before GetWeaponTrailAttack); the bytes add to +0x28,
which is BerserkDamageToEnemy.''',BZ+d('CTHINGGAMEOBJECT_ONHIT')+i('CThing CTCBerserk CSpecialAbilitiesBerserkDef')+'''
void CTCBerserk::IncreaseBerserkDamageToMeMultiplier()
{
    BerserkDamageToEnemy += PDef->BerserkDamageToEnemyMultiplierAdditionPerHit;
}
''')
for a,c in(('0078e4a0','CTCDivineWrath'),('00793a80','CTCUnholyPower')):
    R(a,'''%s::PerCreatureInfo::PerCreatureInfo(const PerCreatureInfo& other) -- memberwise copy of the 0x18-byte record
Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, length 87 bytes.
Shape: each intelligent-pointer copy = base constructor 0x00A01B10, class table, `SetPItem(other.GetPItem())` (0x00A01B50 / 0x00A01B90); `mov eax,esi`, `ret 4`.'''%(c,a.upper()),
    d('CTCBASE CINTELLIGENTPOINTER CINTELLIGENTPOINTER_COPY')+'#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // 0x004D6915 as in Fable.exe\n'+i('CThing '+c)+'''
%s::PerCreatureInfo::PerCreatureInfo(const PerCreatureInfo& other)
    : ActualCreature(other.ActualCreature), FramesToGetHit(other.FramesToGetHit), Effect(other.Effect), DefaultChannel(other.DefaultChannel)
{
}
'''%c)
FM=d('DIVINE_FINALCLEANUP CTCDIVINEWRATH_STOPSOUND_INLINE CTCBASE CTHING CTHING_GETTC_EXPANDED CTHING_STATEACCESS CINTELLIGENTPOINTER CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN CINTELLIGENTPOINTER_COMPARE_NULL_INT IS_THING_ALIVE CCHARSTRING DEF_CLASS_BASE CTCSPECIALABILITIES_FULL CTCSPECIALABILITIES_TURNCOAT CWORLD CWORLD_ENVIRONMENT CENVIRONMENT CENVIRONMENT_DEFAULTTHEME CTCSOUNDPLAYER CMAINGAMECOMPONENT')
for a,c,q,x in(('0078f6e0','DivineWrath','319',''),('00794c10','UnholyPower','','''    if (IS_THING_ALIVE(DarkFacesEffect))
        DarkFacesEffect->Kill(true);
''')):
    R(a,'''CTC%s::FinishMove() -- finish the spell: start the level's fade-out wait, fade the environment back to its default theme, release the ability mutex, fade the build-up and hand effects%s and stop the looping sound
Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, plain `ret`.
Callees: CTCBase::GetWorld @ 0x00686A70, CEnvironment::TransitionToDefaultThemeAllChannels @ 0x006B3950, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020,
CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CTCSpecialAbilities::FadeOrKillEffect @ 0x0072ABD0, CTCSoundPlayer::StopAttachedSound @ 0x0066ADD0.'''%(c,', kill the dark-faces effect' if x else '',a.upper()),
    FM+i('CThing CTCSoundPlayer CTC%s CSpecialAbilities%sDef CTCSpecialAbilities CWorld CEnvironment CMainGameComponent ThingAlive'%(c,c))+'''
void CTC%s::FinishMove()
{
    Finished = true;
    NumFramesToWaitForFadeOut = (long)(CMainGameComponent::GetConstantFPS() * PDef->EnvReturnSecs[SpellLevel]);
    GetWorld().GetEnvironment().TransitionToDefaultThemeAllChannels(2, PDef->EnvReturnSecs[SpellLevel]);
    CTCSpecialAbilities* abilities;
    if (GetParentThing().GetTC(&abilities))
        abilities->UnLockAbilitiyMutex();
    if (IS_THING_ALIVE(BuildUpEffect))
        CTCSpecialAbilities::FadeOrKillEffect(BuildUpEffect);
    if (IS_THING_ALIVE(HandEffect1))
        CTCSpecialAbilities::FadeOrKillEffect(HandEffect1);
    if (IS_THING_ALIVE(HandEffect2))
        CTCSpecialAbilities::FadeOrKillEffect(HandEffect2);
%s    StopSound(LoopingSound);
}
'''%(c,x))
R('0079c660','''CTCBulletTime::CancelForCutscene() -- mark the spell as cancelled by a cut scene and take the component off its thing
Retail: Fable.exe (TLC, VC7.1) function @ 0x0079C660.''',d('CCHARSTRING CDEFSTRINGTABLE CTHING CTHING_STATEACCESS CTCBASE CTCBULLETTIME CTCBULLETTIME_MEMBERS CTCBULLETTIME_CANCELFORCUTSCENE_ONE CINTELLIGENTPOINTER')+i('CThing CTCBulletTime')+'''
void CTCBulletTime::CancelForCutscene()
{
    CutSceneCancel = true;
    Pausable = false;
    GetParentThing().RemoveTC(TCI_BULLET_TIME);
}
''')
WS=d('CTCBASE CTCSPECIALABILITIES_FULL CTCSPECIALABILITIES_EWEAPON_STATE_ONE')
R('0079f680','''CTCWillLightning::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE)
Retail: Fable.exe (TLC, VC7.1) function @ 0x0079F680.''',WS+d('CCHARSTRING CTCWILLLIGHTNING_CLASS VT_CTCWILLLIGHTNING CTCWILLLIGHTNING_SETWEAPONSTATE_ONE')+i('fable_string.h CTCSpecialAbilities CTCWillLightning')+'''
void CTCWillLightning::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE state)
{
    WeaponState = state;
}
''')
R('007c5440','''CTCGhostSword::SetAICast(long level) -- an AI casts the spell at this level
Retail: Fable.exe (TLC, VC7.1) function @ 0x007C5440. SpellLevel is +0x3c.''',d('CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING CTHING_STATEACCESS BASE_OBJECT CINTELLIGENTPOINTER CINTELLIGENTPOINTER_COPY CTCGHOSTSWORD CTCGHOSTSWORD_FRAME CTCGHOSTSWORD_CAST_SETTERS')+i('fable_string.h CThing CTCGhostSword')+'''
void CTCGhostSword::SetAICast(long level)
{
    SpellLevel = level;
}
''')
R('007c7810','''CTCTurncoat::SetTurncoatTimeLast(float seconds) -- how long the spell lasts; it starts now while the creature still resists
Retail: Fable.exe (TLC, VC7.1) function @ 0x007C7810.''',d('CMAINGAMECOMPONENT CTCBASE CTHING CINTELLIGENTPOINTER CTCTURNCOAT')+i('CThing CMainGameComponent CTCTurncoat')+'''
void CTCTurncoat::SetTurncoatTimeLast(float seconds)
{
    long frames = (long)(CMainGameComponent::GetConstantFPS() * seconds);
    TurncoatTimeLast = frames;
    if (CurrentTurncoatedness < CreatureTurncoatResistance)
        WillTurncoatTimer = frames;
}
''')
R('007c8660','''CTCFireballSpell::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE state) -- store the weapon state and pick the hand the fireball attaches to
Retail: Fable.exe (TLC, VC7.1) function @ 0x007C8660, length 82 bytes.
Callees: CCharString::operator=(const CCharString&) @ 0x0099EFB0 on FireballAttachmentName; PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME 0x013BAC30 and
SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME 0x013BAC34 (Ego_r.pdb + FableWin.pdb).
Shape: a three-case `switch` lowered to `sub eax,0 ; je / dec eax ; je / dec eax ; jne`; every case ends in the assignment, which becomes a tail jump reusing the
`state` argument slot for the string's address; case 0 selects the address with a ternary.''',WS+d('CCHARSTRING CINTELLIGENTPOINTER CTCFIREBALLSPELL CTCFIREBALLSPELL_MEMBERS CTCFIREBALLSPELL_SETWEAPONSTATE_ONE')+i('fable_string.h CTCSpecialAbilities CTCFireballSpell')+'''
extern const CCharString PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;      // 0x013BAC30
extern const CCharString SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;    // 0x013BAC34

void CTCFireballSpell::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE state)
{
    WeaponState = state;
    switch (state) {
    case CTCSpecialAbilities::EMPTY_HANDED:
        FireballAttachmentName = LeftHandAnim ? SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME : PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;
        break;
    case CTCSpecialAbilities::WEAPON_IN_HAND:
        FireballAttachmentName = SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;
        break;
    case CTCSpecialAbilities::BOW_IN_HAND:
        FireballAttachmentName = PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;
        break;
    }
}
''')
R('007cca80','''CTCMultiStrike::GetPerHitDamageMultiplier() const -- the def's multiplier for the spell level
Retail: Fable.exe (TLC, VC7.1) function @ 0x007CCA80.''',d('CTCMULTISTRIKE_ORIGINAL_DECLARATIONS_PASS22 CCHARSTRING CDEFSTRINGTABLE DEF_CLASS_BASE CTCBASE CTHING CINTELLIGENTPOINTER CTCMULTISTRIKE_MEMBERS')+i('fable_string.h stlport/fable_containers.h CThing CTCBase CIntelligentPointer CDefPointer CTCMultiStrike CSpecialAbilitiesMultiStrikeDef')+'''
float CTCMultiStrike::GetPerHitDamageMultiplier() const
{
    return PDef->PerHitDamagerMultiplier[SpellLevel];
}
''')
R('007e0700','''CTCHeroSpecialMovement::IsAvailableForSprint() const -- sprinting is allowed while a sprint still has frames left, or when enough frames have recharged for a new one
Retail: Fable.exe (TLC, VC7.1) function @ 0x007E0700, 69 bytes (+11 int3 padding).
Shape: the minimum frames (`fild fps ; fmul def+2Ch`) are computed into the one-word float frame before the global flag test; `fld ; fcomp ; fnstsw ;
test ah,41h ; je` is the ordered `>` (true path), `jne` its negation; the two exits share `mov al,1` / `xor al,al` tails.''',d('CTCBASE DEF_CLASS_BASE CMAINGAMECOMPONENT CHEROSPECIALMOVEMENTDEF CTCHEROSPECIALMOVEMENT_ISAVAILABLEFORSPRINT_ONE')+i('CMainGameComponent CHeroSpecialMovementDef CTCHeroSpecialMovement')+'''
namespace NGlobalConsole { extern bool EnableHeroSprint; }   // 0x013B86C5 (Ego_d)

bool CTCHeroSpecialMovement::IsAvailableForSprint() const
{
    float minimumFrames = CMainGameComponent::GetConstantFPS() * PHeroSpecialMovementDef->MinimumNumberOfSecondsLeftToBeAllowedToSprint;
    if (!NGlobalConsole::EnableHeroSprint)
        return false;
    if (Sprinting && SprintFramesRemaining > 0.0f)
        return true;
    if (SprintFramesRemaining > minimumFrames)
        return true;
    return false;
}
''')
