import subprocess,glob,re
N='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/'
def head(a): return open(glob.glob(W+'src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0],encoding='latin-1',newline='').read().replace('\r\n','\n')
def put(a,t): open(N+'handrows/%s.cpp'%a,'w',encoding='latin-1',newline='').write(t)
H='''#ifndef FABLE_ENGINE_NCREATUREMODE_%s_H
#define FABLE_ENGINE_NCREATUREMODE_%s_H
// NCreatureMode::%s (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table %s; names Ego_r.pdb + FableWin.pdb + Ego_d.pdb.
%s// Layout: Ego_r.pdb (no STL container, so the offsets are retail's), sizeof 0x74. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's %d slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
%s}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::%s) == 0x74);
#endif
'''
def hd(c,tab,n,body,more=''): open(N+'handinc/NCreatureMode_%s.h'%c,'w',newline='').write(H%(c.upper(),c.upper(),c,tab,more,n,body,c))
hd('CModeBerserk','0x01267F00',12,'''class CModeBerserk : public CModeStandBase {
public:
    CModeBerserk(CThing& thing);                                         // 0x007409C0
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);   // 0x00742A80
    virtual unsigned long GetType() const;                               // slot 1, 0x00740A40
    virtual void FrameUpdate();                                          // slot 3, 0x008D9530
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00740A50
    virtual void OnDeactivate();                                         // slot 6, 0x008D6830
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
''')
hd('CModeCarryingWeaponStand','0x012856E4',13,'''class CModeCarryingStandBase : public CModeStandBase {                    // table 0x01267400
public:
    CModeCarryingStandBase(CThing& thing) : CModeStandBase(thing) { }    // expanded in 0x008D7C20; own copy 0x0073D980
    virtual void FrameUpdate();                                          // slot 3, 0x008D88A0
    virtual void OnDeactivate();                                         // slot 6, 0x008D8960
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;           // slot 9, 0x0073D9A0
protected:
    virtual long GetHoldingAnimIndex() const = 0;                        // slot 12 (_purecall in 0x01267400)
};
class CModeCarryingWeaponStand : public CModeCarryingStandBase {
public:
    CModeCarryingWeaponStand(CThing& thing);                             // 0x008D7C20
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);   // 0x0073A0A0
    virtual unsigned long GetType() const;                               // slot 1, 0x008E35D0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x008E35E0
    virtual void OnActivate();                                           // slot 5, 0x008D87C0
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;           // slot 9, 0x008E35F0
protected:
    virtual long GetHoldingAnimIndex() const;                            // slot 12, 0x008E3600
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
''','''// Also here: its base NCreatureMode::CModeCarryingStandBase, shared by the modes that carry something (CModeCarryingPlateStand too). Evidence: RTTI of
// Fable.exe (CModeCarryingWeaponStand and CModeCarryingPlateStand : CModeCarryingStandBase : CModeStandBase : CModeBase); its class table 0x01267400 has 13
// slots, slot 12 is _purecall; Ego_r.pdb class record: sizeof 0x68, no members of its own; the three functions with a body have these names in the PDBs.
''')
for a,c,lit,tab,n in (('007409c0','CModeBerserk','BERSERK_NO_WEAPON','0x01267F00',12),('008d7c20','CModeCarryingWeaponStand','','0x012856E4',13)):
    t=head(a); i=t.index('class CThing;'); c0=t[:i]
    c0=c0.replace('(CThing*)','(CThing&)',1).replace('CBase_00861e00','CModeStandBase')
    l=c0.split('\n'); l.insert(1,'// Leaf: ??0%s@NCreatureMode@@QAE@AAVCThing@@@Z'%c)
    l=[x for x in l if x.strip()]; l.append('// Class (account C, 2026-12-24): the shared engine/NCreatureMode_%s.h in place of the local copies, in its namespace; the class table %s has retail\'s %d slots.'%(c,tab,n))
    b='CModeStandBase' if n==12 else 'CModeCarryingStandBase'
    put(a,'\n'.join(l)+'''
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_%s.h"
namespace NCreatureMode {
%s::%s(CThing& thing)
    : %s(thing), Filter("%s")
{
}
}
'''%(c,c,c,b,lit))
put('008e35f0','''// NCreatureMode::CModeCarryingWeaponStand::IsAllowingPlayerSpecialMovementMoves() const -- true (`mov al,1 ; ret`)
// Leaf: ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingWeaponStand@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E35F0, slot 9 of the class table 0x012856E4; no other caller.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeCarryingWeaponStand.h"
bool NCreatureMode::CModeCarryingWeaponStand::IsAllowingPlayerSpecialMovementMoves() const { return true; }
''')
t=head('008d9530'); l=t.split('\n')
put('008d9530','''// NCreatureMode::CModeBerserk::FrameUpdate() -- select berserk animation group, restart changed mode, then update base frame.
// Leaf: ?FrameUpdate@CModeBerserk@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D9530, 278 bytes; slot 3 of the class table 0x01267F00, which has OnActivate 0x008621A0 in slot 5 and OnDeactivate 0x008D6830 in slot 6.
// Name: Ego_r.pdb (0x0081AF00) + FableWin.pdb + Ego_d.pdb.
// Naming (NF209, 2026-11-20, q11692): the hash call is FableWin.pdb ?SetCurrentGroupName@CAnimFilterOfGroup@@QAEXABVCCharString@@@Z (0x01DD3450), retail's
//   out-of-line copy 0x0073DFF0. The saved copy of the old group is a CCharString built by the copy constructor 0x0099EC30.
// Name fix (NF185, 2026-11-20, q4457): the inequality is CCharString::operator!=(const CCharString&) const 0x0099E900 (Ego_r.pdb ??9CCharString@@QBE_NABV0@@Z).
// Name fix (WN2D, 2026-12-01, wfn2 pool 4): 0x006A15A0 is Ego_r.pdb / FableWin.pdb ?IsThingCarryingMeleeWeapon@CTCCarrying@@SI_NABVCThing@@@Z.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeBerserk.h and the shared CThing, CTCCarrying and CTCWeapon in place of the local copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_SETCURRENTGROUPNAME_INLINE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCCARRYING_ISTHINGCARRYINGMELEEWEAPON
#define FABLE_RETAIL_CTCWEAPON
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/EWeaponClass.h"
#include "engine/CTCCarrying.h"
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT                              // after CThing.h: these two only give CTCWeapon::GetWeaponClass
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#include "engine/CTCWeapon.h"
#include "engine/NCreatureMode_CModeBerserk.h"
void NCreatureMode::CModeBerserk::FrameUpdate()
{
    CCharString group;
    if (CTCCarrying::IsThingCarryingMeleeWeapon(ParentThing)) {
        CTCCarrying* carrying;
        if (ParentThing.GetTC(TCI_CARRYING, &carrying)) {
            CThing* item = carrying->GetThingInPrimarySlot();
            if (item && !item->IsDead()) {
                CTCWeapon* weapon;
                if (item->GetTC(TCI_WEAPON, &weapon) && weapon->GetWeaponClass() == WC_HEAVY)
                    group = "BERSERK_WITH_HEAVY_SWORD";
                else
                    group = "BERSERK_WITH_SWORD";
            }
        }
        else
            group = "BERSERK_WITH_SWORD";
    }
    else
        group = "BERSERK_NO_WEAPON";
    bool changed;
    {
        CCharString previous(Filter.Group);
        changed = previous != group;
    }
    if (changed) {
        Filter.SetCurrentGroupName(group);
        OnDeactivate();
        OnActivate();
    }
    CModeStandBase::FrameUpdate();
}
''')

for a,c,ct in (('00742a80','CModeBerserk','0x007409C0'),('0073a0a0','CModeCarryingWeaponStand','0x008D7C20')):
    t=head(a); l=t[:t.index('class CThing;')].replace('landed -- byte','landed -- byte').split('\n'); l=[x for x in l if x.strip()]
    l=[x for x in l if 'is taken from the constructor' not in x]
    l=[x.replace('One of 18 bodies of this shape; the class','One of 18 bodies of this shape.') for x in l]
    l.insert(1,'// Leaf: ?Alloc@%s@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z'%c)
    l.append('// Name: Ego_r.pdb + FableWin.pdb + Ego_d.pdb; CTCCreatureModeManager::RegisterModes 0x0073B130 already calls it by this name.')
    l.append('// Class (account C, 2026-12-24): the shared engine/NCreatureMode_%s.h in place of the local copy.'%c)
    put(a,'\n'.join(l)+"""
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_%s.h"
CTCCreatureModeManager::CModeBase* __fastcall NCreatureMode::%s::Alloc(CThing& thing)
{
    return new %s(thing);
}
"""%(c,c,c))
