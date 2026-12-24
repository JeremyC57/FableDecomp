"""gd2.py : GetDef kit, part 2 (view4): header opt-ins and the CTCHeroAttachableAppearanceModifiers rows"""
import os,re,glob,subprocess
W=os.environ['W']; V=os.environ['L']+'/view4/'; os.chdir(W); E=V+'rebuild/include/engine/'
p=E+'CDefClassBase_GetSubDef.h'; s=open(p).read(); M='FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY'
if M not in s:
    i=s.index('#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTRAPDEF_SIZE_BODY'); j=s.index('#ifdef FABLE_RETAIL_CDEFPOINTER_CINVENTORYITEMDEF_RELEASE_SIZE_BODY'); b=s[i:j]
    b=b.replace('CTRAPDEF','CAPPEARANCEMODIFIERDEF').replace('CTrapDef','CAppearanceModifierDef').replace('0x00788E53 (162 B;','0x0057FF92 (162 B;')
    b=b.replace('#include "engine/CAppearanceModifierDef.h"\n','''#include "engine/CAppearanceModifierDef.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
// SetDynamicCast<CDefClassBase const>: the REREAD text of engine/CDefPointer.h; home 0x00592E9E (size, no frame pointer).
template<> template<> FABLE_DEFPTR_INLINE void CDefPointer<const CAppearanceModifierDef>::SetDynamicCast(const CDefPointer<const CDefClassBase>& other)
{
    if (Object != other.InternalGetObject()) {
        Release();
        Object = other.InternalGetObject();
        if (Object) Object->AddRef();
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
''',1)
    s=s[:j]+b+s[j:]; open(p,'w').write(s)
s=open(p).read(); M='FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CVILLAGEDEF_SIZE_BODY'
if M not in s:
    i=s.index('#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTRAPDEF_SIZE_BODY'); j=s.index('#ifdef FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY'); b=s[i:j]
    b=b.replace('CTRAPDEF','CVILLAGEDEF').replace('CTrapDef','CVillageDef').replace('0x00788E53','0x0065F440').replace('CVILLAGEDEF_STATGETTYPENAME','CVILLAGEDEF_TYPENAME_INLINE')
    s=s[:j]+b+s[j:]; open(p,'w').write(s)
p=E+'CVillageDef.h'; s=open('rebuild/include/engine/CVillageDef.h').read(); k=s.rindex('#endif'); open(p,'w').write(s[:k]+'''#ifdef FABLE_RETAIL_CVILLAGEDEF_TYPENAME_INLINE
// Opt-in (ED2, 2026-12-24, row 0x00659164): ?StatGetTypeName@CVillageDef@@SI?AVCCharString@@XZ expanded in GetSubDef<CVillageDef> (0x0065F440
// builds the literal "CVillageDef" itself). Definition of the member declared above; needs fable_string.h before this header.
inline CCharString FABLE_FASTCALL CVillageDef::StatGetTypeName() { return CCharString("CVillageDef", -1); }
#endif
'''+s[k:])
p=E+'CTCHeroAttachableAppearanceModifiers.h'; s=open(p).read(); M='FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_MODIFIER_EDITS'
if M not in s:
    k='#ifdef FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HIDDENMATERIALS\n'; assert s.count(k)==1
    s=s.replace(k,'''#ifdef %s
    // Opt-in (ED2, 2026-12-24, rows 0x00706040 / 0x00706290 / 0x00706370 / 0x007066A0 / 0x00706880 / 0x00706950; needs _LIST for the enum): the members that
    // Ego_r.pdb and FableWin.pdb name, out of line in retail. Declarations only: no layout change.
    bool IsNaked() const;                                              // 0x00706290
    void RemoveAppearanceModifier(long);                               // 0x00706370
    void RemoveAppearanceModifiersCoveringBodyArea(long, EHeroAttachableAppearanceModifierType);   // 0x007066A0
    void AddAppearanceModifier(long);                                  // 0x00706880
private:
    void UpdateHiddenModifiers();                                      // 0x00706040
public:
#endif
'''%M+k,1)
    k='''        long DefIndex;
        bool Rendered;
    };
'''; assert s.count(k)==1
    s=s.replace(k,'''        long DefIndex;
        bool Rendered;
#ifdef %s
        CModifierEntry(long def_index, bool rendered) : DefIndex(def_index), Rendered(rendered) {}   // FableWin.pdb ??0CModifierEntry@CTCHeroAttachableAppearanceModifiers@@QAE@J_N@Z
#endif
    };
'''%M,1); open(p,'w').write(s)
p=V+'rebuild/include/stlport/fable_action_params_list.h'; s=open('rebuild/include/stlport/fable_action_params_list.h').read(); t=s.split('\n')
i=next(k for k,l in enumerate(t) if l.startswith('template<> inline _List_base<long,')); j=next(k for k,l in enumerate(t) if 'list<long>::push_back(long const& x)' in l); body='\n'.join(t[i:j+4])
blk='''
#ifdef FABLE_RETAIL_STLP_LONG_LIST_SIZE_OWNERS
// Opt-in (ED2, 2026-12-24, row 0x00706B50): the list<long> half of the block above, token for token, for a TU that needs only that list.
// Homes: 0x0042AB58 (constructor), 0x0042A168 (clear), 0x0042AB73 (destructor), 0x00429FE3 (_M_create_node), 0x0042AB33 (insert),
// 0x0042B687 (push_back), all size-mode copies. No optimize pragma may stand before this include.
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
namespace std {
'''+body+'''
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif // FABLE_RETAIL_STLP_LONG_LIST_SIZE_OWNERS
'''
k=s.index('#endif // FABLE_RETAIL_STLP_ACTION_LIST_OWNERS_PASS33\n')+len('#endif // FABLE_RETAIL_STLP_ACTION_LIST_OWNERS_PASS33\n'); open(p,'w').write(s[:k]+blk+s[k:])
D='''#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_MODIFIER_EDITS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
@X#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTextureReplacementDef.h"
#include "engine/CWorld.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

'''
B={'00706290':('','''bool CTCHeroAttachableAppearanceModifiers::IsNaked() const
{
    const std::vector<CModifierEntry>& modifiers = AppearanceModifiers[APPEARANCE_CLOTHING];
    for (std::vector<CModifierEntry>::const_iterator it = modifiers.begin(); it != modifiers.end(); ++it) {
        CDefPointer<const CThingObjectDef> object_def;
        CDefPointer<const CAppearanceModifierDef> modifier_def;
        if (GetDefinitionManager().GetDef(it->DefIndex, &object_def) && object_def->GetSubDef(&modifier_def) && modifier_def->MorphGraphics.GetNoGraphics() > 0)
            return false;
    }
    return true;
}
'''),
'00706370':('#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE\n','''void CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifier(long def_index)
{
    CDefPointer<const CThingObjectDef> object_def;
    CDefPointer<const CAppearanceModifierDef> modifier_def;
    if (GetDefinitionManager().GetDef(def_index, &object_def)) {
        if (object_def->GetSubDef(&modifier_def)) {
            std::vector<CModifierEntry>& modifiers = AppearanceModifiers[modifier_def->AppearanceType];
            for (std::vector<CModifierEntry>::iterator it = modifiers.begin(); it != modifiers.end(); ) {
                if (it->DefIndex == def_index)
                    it = modifiers.erase(it);
                else
                    ++it;
            }
            Changed = true;
        }
    }
    FrameLastChanged = PeekWorld().GetFrame();
}
'''),
'007066a0':('#define FABLE_RETAIL_STLP_LIST\n','''void CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifiersCoveringBodyArea(long body_area_flags,
                                                                                     EHeroAttachableAppearanceModifierType type)
{
    std::vector<CModifierEntry>& modifiers = AppearanceModifiers[type];
    std::list<long> to_remove;
    for (std::vector<CModifierEntry>::iterator it = modifiers.begin(); it != modifiers.end(); ++it) {
        CDefPointer<const CThingObjectDef> object_def;
        CDefPointer<const CAppearanceModifierDef> modifier_def;
        if (GetDefinitionManager().GetDef(it->DefIndex, &object_def)) {
            if (object_def->GetSubDef(&modifier_def)) {
                long covers = modifier_def->CoversBodyAreaFlags;
                if (covers & body_area_flags) {
                    bool remove = true;
                    if (type == APPEARANCE_CLOTHING && (body_area_flags & 0x100) && (covers & 0x100))
                        remove = (covers & body_area_flags & ~0x100) != 0;
                    if (remove)
                        to_remove.push_back(it->DefIndex);
                }
            }
        }
    }
    for (std::list<long>::iterator it = to_remove.begin(); it != to_remove.end(); ++it)
        RemoveAppearanceModifier(*it);
    FrameLastChanged = PeekWorld().GetFrame();
}
'''),
'00706880':('#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE\n','''void CTCHeroAttachableAppearanceModifiers::AddAppearanceModifier(long def_index)
{
    CDefPointer<const CThingObjectDef> object_def;
    CDefPointer<const CAppearanceModifierDef> modifier_def;
    if (GetDefinitionManager().GetDef(def_index, &object_def) && object_def->GetSubDef(&modifier_def)) {
        AppearanceModifiers[modifier_def->AppearanceType].push_back(CModifierEntry(def_index, true));
        Changed = true;
    }
    FrameLastChanged = PeekWorld().GetFrame();
}
'''),
'00706b50':('#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_LONG_LIST_SIZE_OWNERS\n#include "stlport/fable_action_params_list.h"\n#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_COVERS\n','''std::list<long> CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags(long flags, EHeroAttachableAppearanceModifierType type) const
{
    const std::vector<CModifierEntry>& modifiers = AppearanceModifiers[type];
    std::list<long> result;
    for (std::vector<CModifierEntry>::const_iterator it = modifiers.begin(); it != modifiers.end(); ++it) {
        CDefPointer<const CThingObjectDef> object_def;
        CDefPointer<const CAppearanceModifierDef> modifier_def;
        if (GetDefinitionManager().GetDef(it->DefIndex, &object_def) && object_def->GetSubDef(&modifier_def)
            && (modifier_def->CoversBodyAreaFlags & flags))
            result.push_back(it->DefIndex);
    }
    return result;
}
''')}
B['00706040']=('#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE   // expanded here\n','''void CTCHeroAttachableAppearanceModifiers::UpdateHiddenModifiers()
{
    for (int type = 0; type < 3; ++type) {
        std::vector<CModifierEntry>& modifiers = AppearanceModifiers[type];
        for (std::vector<CModifierEntry>::iterator it = modifiers.begin(); it != modifiers.end(); ++it)
            it->Rendered = true;
    }
    for (int upper_type = 2; upper_type > 0; --upper_type) {
        std::vector<CModifierEntry>& upper = AppearanceModifiers[upper_type];
        for (std::vector<CModifierEntry>::iterator it = upper.begin(); it != upper.end(); ++it) {
            CDefPointer<const CThingObjectDef> object_def;
            CDefPointer<const CAppearanceModifierDef> modifier_def;
            if (!it->Rendered)
                continue;
            if (!GetDefinitionManager().GetDef(it->DefIndex, &object_def))
                continue;
            if (object_def->GetSubDef(&modifier_def)) {
                unsigned long covers = modifier_def->CoversBodyAreaFlags;
                for (int lower_type = upper_type - 1; lower_type >= 0; --lower_type) {
                    std::vector<CModifierEntry>& lower = AppearanceModifiers[lower_type];
                    for (std::vector<CModifierEntry>::iterator lit = lower.begin(); lit != lower.end(); ++lit) {
                        CDefPointer<const CThingObjectDef> lower_object_def;
                        CDefPointer<const CAppearanceModifierDef> lower_modifier_def;
                        if (!GetDefinitionManager().GetDef(lit->DefIndex, &lower_object_def))
                            continue;
                        if (lower_object_def->GetSubDef(&lower_modifier_def) && (lower_modifier_def->CoversBodyAreaFlags & covers))
                            lit->Rendered = false;
                    }
                }
            }
        }
    }
}
''')
B['00706950']=('#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE\n#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ADDWITHREPLACE\n#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER\n#define FABLE_RETAIL_CMAINGAMECOMPONENT\n','#include "engine/C3DVector.h"\n#include "engine/CMessageEventManager.h"\n#include "engine/CMainGameComponent.h"\n\nvoid CTCHeroAttachableAppearanceModifiers::AddAppearanceModifierWithReplace(long def_index)\n'+"""{
    CDefPointer<const CThingObjectDef> object_def;
    CDefPointer<const CAppearanceModifierDef> modifier_def;
    if (GetDefinitionManager().GetDef(def_index, &object_def) && object_def->GetSubDef(&modifier_def)) {
        RemoveAppearanceModifiersCoveringBodyArea(modifier_def->CoversBodyAreaFlags, (EHeroAttachableAppearanceModifierType)modifier_def->AppearanceType);
        AppearanceModifiers[modifier_def->AppearanceType].push_back(CModifierEntry(def_index, true));
        Changed = true;
        if (modifier_def->AppearanceType == 0) {
@M        }
    }
    FrameLastChanged = PeekWorld().GetFrame();
}
""".replace('@M',''.join("""            if (modifier_def->CoversBodyAreaFlags & %s) {
                C3DVector position(0.0f, 0.0f, 0.0f);
                CWorld* world = &GetWorld();
                world->GetMessageEventManager().AddMessage(MESSAGE_EVENT_%s_TYPE_CHANGED, CMainGameComponent::GetConstantFPS(), position, 0, 0, 0, 0, def_index);
            }
"""%q for q in (('0x10','HAIR'),('0x80','BEARD'),('0x100','MOUSTACHE')))))
ES='00706290 007066a0'.split(); TAIL='''// The template copies of this object (list<long>, CDefPointer::SetDynamicCast) take the state at the end of the file: size, as at their homes.
#ifdef _MSC_VER
#pragma optimize("", on)
#pragma optimize("s", on)
#endif
'''
TAILY='''// The object's copy of GetDef<CThingObjectDef> takes the state at the end of the file: size mode with a frame pointer, as its home 0x0042B040.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
'''
for a,(x,b) in B.items():
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=subprocess.check_output(['git','show','HEAD:'+f],text=True); h=''.join(l+'\n' for l in t.split('\n')[:next(i for i,l in enumerate(t.split('\n')) if not l.startswith('//'))])
    d=D.replace('@X',x)
    if a=='00706040': d=''.join(l+'\n' for l in d.rstrip('\n').split('\n') if 'GETDEF_GLOBAL_BODY' not in l and 'GETDEF_CTHINGOBJECTDEF_SIZE' not in l)
    open(V+'draft/%s.cpp'%a,'w').write(h+d+b+(TAIL if a in ES else TAILY if a=='00706040' else ''))

f=glob.glob('rebuild/src/compiled/*/*/*_00708600.cpp')[0]; t=subprocess.check_output(['git','show','HEAD:'+f],text=True); h=''.join(l+'\n' for l in t.split('\n')[:next(i for i,l in enumerate(t.split('\n')) if not l.startswith('//'))])
open(V+'draft/00708600.cpp','w').write(h+D.replace('@X','#define FABLE_RETAIL_STLP_VECTOR\n')+'''namespace {
// Emission helper, never called: the private CModifierEntry is deduced, not named; the call is not expanded, so the object holds the home.
#pragma inline_depth(0)
template <class E> void EmitErase(std::vector<std::vector<E> >& lists) { lists[0].erase(lists[0].begin()); }
void EmitHome(CTCHeroAttachableAppearanceModifiers& modifiers) { EmitErase(modifiers.AppearanceModifiers); }
#pragma inline_depth()
}
''')
