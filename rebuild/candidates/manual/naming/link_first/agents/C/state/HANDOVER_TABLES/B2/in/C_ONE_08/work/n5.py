from hx import *
E('0065e8b8',('template <class _Tp> struct _List_iterator {','template <class _Tp> struct _Nonconst_traits;\ntemplate <class _Tp, class _Traits> struct _List_iterator {'),('_List_iterator<CIntelligentPointer<CThingBuilding> >&, int','_List_iterator<CIntelligentPointer<CThingBuilding>, _Nonconst_traits<CIntelligentPointer<CThingBuilding> > >&, long'))
E('00672530',('namespace std {\ntemplate <class _Tp> class vector {','namespace std {\ntemplate <class _Tp> class allocator;\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector {'),
 ('TransferBinaryIn(CMemoryDataInputStreamReader* stream, ENavigatorType* value);','TransferBinaryIn(CMemoryDataInputStream& stream, ENavigatorType& value);'),
 ('GFSerialiseVectorBinaryIn(CMemoryDataInputStreamReader& stream, std::vector<T>& out)','GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, std::vector<T>& out)'),('ReadCount(stream, &count);','ReadCount(static_cast<CMemoryDataInputStreamReader&>(stream), &count);'),('TransferBinaryIn(&stream, &out[i])','TransferBinaryIn(stream, out[i])'),
 ('GFSerialiseVectorBinaryIn<ENavigatorType>(CMemoryDataInputStreamReader& stream','GFSerialiseVectorBinaryIn<ENavigatorType>(CMemoryDataInputStream& stream'))
T('006b63c0',d('CARRAY C3DVECTOR CENVIRONMENT CENVIRONMENT_TICKSTATES CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS STLP_VECTOR_ASSIGN')+i('CEnvironment')+'''
// The assignment is compiler-generated in the PDBs (no source lines): inline here, written out for the use below.
inline CEnvironment::CEnvironmentGameTickState& CEnvironment::CEnvironmentGameTickState::operator=(const CEnvironmentGameTickState& other)
{
    for (long i = 0; i < 6; ++i)
        BlendedTheme[i] = other.BlendedTheme[i];
    Time = other.Time;
    WindSpeed = other.WindSpeed;
    WindDirection = other.WindDirection;
    ThemeWindSpeed = other.ThemeWindSpeed;
    ThemeWindDirection = other.ThemeWindDirection;
    SunVector = other.SunVector;
    MoonVector = other.MoonVector;
    DiffuseVector = other.DiffuseVector;
    ShadowVector = other.ShadowVector;
    OverrideWindDirection = other.OverrideWindDirection;
    OldWindDirection = other.OldWindDirection;
    OldWindSpeed = other.OldWindSpeed;
    return *this;
}
void AssignEnvironmentState(CEnvironment::CEnvironmentGameTickState& a, const CEnvironment::CEnvironmentGameTickState& b) { a = b; }
''','CEnvironment::CEnvironmentGameTickState::operator=(const CEnvironmentGameTickState&)')
T('006b7f70',d('FABLE_STLP_OUTOFLINE_UNINIT_COPY FABLE_STLP_OUTOFLINE_UNINIT_FILL_N STLP_VECTOR STLP_VECTOR_OVERFLOW_OUTOFLINE')+i('stlport/fable_containers.h')+'''class CGameMapCell { public:
    unsigned char AtmosThemes[3];                            // +0x0
    unsigned char AtmosBlends[2];                            // +0x3
    signed char   SoundTheme;                                // +0x5
    unsigned char Music;                                     // +0x6
};
template void std::vector<CGameMapCell>::_M_insert_overflow(CGameMapCell*, const CGameMapCell&, const std::__false_type&, unsigned int, bool);
''')
T('006b8300',d('CENVIRONMENTSPELLEFFECTINTERPOLATOR_CANCELRADIALBLURFADE_ONE')+i('CEnvironmentSpellEffectInterpolator')+'''
void CEnvironmentSpellEffectInterpolator::CancelRadialBlurFade()
{
    RadialBlurFadeActive = false;
}
''','CEnvironmentSpellEffectInterpolator::CancelRadialBlurFade()')
SP='CSCREENEFFECTPRIORITYSTACK_FULL '
RC='CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS '
T('006b8350',d(SP+RC+'CSCREENEFFECTPRIORITYSTACK_RADIALBLURPARAMS_ONE CENVIRONMENTSPELLEFFECTINTERPOLATOR_BULLETTIME_PASS23')+i('CEnvironmentSpellEffectInterpolator')+'''
CEnvironmentSpellEffectInterface::CRadialBlurParams CEnvironmentSpellEffectInterpolator::GetRadialBlurParam(void* handle) const
{
    return ScreenEffectPriorityStack.GetRadialBlurParam(handle);
}
''','CEnvironmentSpellEffectInterpolator::GetRadialBlurParam(void*) const -- the parameters of an entry of the screen effect stack')
SS=d(SP+RC+'CSCREENEFFECTPRIORITYSTACK_RADIALBLURPARAMS_ONE STLP_SET STLP_SET_FIND_TEMPLATE STLP_TREE_FIND_TEMPLATE')+i('NScreenEffect_CScreenEffectPriorityStack')+'namespace NScreenEffect {\n'
def st(a,sig,body,ret=''):
    T(a,SS+sig+'\n{\n    CStackEntry* entry = static_cast<CRadialBlurEntry*>(key);\n    std::set<CStackEntry*>::iterator it = RadialBlurKeys.find(entry);\n    if (it != RadialBlurKeys.end())'+(' ' if body[0]=='{' else '\n        ')+body+'\n'+ret+'}\n}\n')
st('00880f60','CEnvironmentSpellEffectInterface::CRadialBlurParams CScreenEffectPriorityStack::GetRadialBlurParam(void* key) const','{\n        const CRadialBlurEntry* found = static_cast<CRadialBlurEntry*>(*it);\n        return found->param;\n    }','    return CEnvironmentSpellEffectInterface::CRadialBlurParams();\n')
st('00881010','void CScreenEffectPriorityStack::SetAreaCenter(void* key, const C3DVector& center)','static_cast<CRadialBlurEntry*>(*it)->posparam.AreaCenter = center;')
st('008810c0','void CScreenEffectPriorityStack::SetBlurCenter(void* key, const C3DVector& center)','static_cast<CRadialBlurEntry*>(*it)->posparam.BlurCenter = center;')
st('00881150','void CScreenEffectPriorityStack::SetAreaTrackPos(void* key, ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION track)','static_cast<CRadialBlurEntry*>(*it)->posparam.AreaTrackPos = track;')
st('008811d0','void CScreenEffectPriorityStack::SetBlurTrackPos(void* key, ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION track)','static_cast<CRadialBlurEntry*>(*it)->posparam.BlurTrackPos = track;')
SH=i('fable_compiler.h')+d('CWIDESTRING CCHARSTRING CDEFSTRINGTABLE DEF_CLASS_BASE')
MM='typedef std::pair<long, CMusicManager::CRegisteredMusicEntry> TElem;\ntypedef CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry> TLess;\n'
FI='class CCountedPointer_;\n'
T('006bb140',d('DEF_CLASS_BASE STLP_SORT_FASTCALL STLP_SORT_FASTCALL_BODY STLP_SORT_FINAL_INSERTION_OUTOFLINE')+i('CCountedPointer stlport/fable_containers.h CVectorMap')+'''class CFaction;
typedef std::pair<unsigned long, CCountedPointer<CFaction> > TElem;
template void __fastcall std::sort(TElem*, TElem*, CKeyPairCompareLess<unsigned long, CCountedPointer<CFaction> >);
''','std::sort over the factions by number -- introsort to the depth limit, then the final insertion sort')
T('006bd830',SH+i('CMusicManager')+'''
void CMusicManager::PauseMusic(bool pause)
{
    Paused = pause;
}
''','CMusicManager::PauseMusic(bool)')
T('006bf500',SH+d('CVECTORMAP_INSERT_KEYVALUE CVECTORMAP_INSERT_VALUE_TYPE STLP_VECTOR_PUSHBACK_OUTOFLINE')+i('CMusicManager')+'template void CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Insert(const long&, const CMusicManager::CRegisteredMusicEntry&);\n','CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Insert(const long&, const CRegisteredMusicEntry&)')
T('006bf700',SH+d('STLP_SORT_FASTCALL CVECTORMAP_SORT')+i('stlport/fable_containers.h CMusicManager')+'template void CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Sort();\n','CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Sort()')
T('006bf720',SH+d('STLP_SORT_FASTCALL CVECTORMAP_SORT')+i('stlport/fable_containers.h CMusicManager')+'template void CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Update();\n','CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Update() -- sorts the map when it is dirty')
E('006be080',(B('struct CRegisteredMusicEntry {','struct CRegisteredMusicPair {'),'''namespace std {
template <class A, class B> struct pair {
    A first;                              // +0x00
    B second;                             // +0x04
    pair(const A& a, const B& b) : first(a), second(b) {}
};
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:
    T* Start;
    T* Finish;
    T* EndOfStorage;
    void push_back(const T& value);                                                         // 0x006BF410
};
template <class I, class C> void __fastcall sort(I first, I last, C comp);                  // 0x006BF6A0
}
template <class K, class V> class CKeyPairCompareLess { };
struct CRegisteredMusicPair {'''),(B('struct CRegisteredMusicPair {','struct CRegisteredMusicMap {'),'template <class T> struct CRegisteredMusicMap {'),
 ('    CRegisteredMusicVector Entries;\n    CKeyPairCompareLess Compare;','    std::vector<std::pair<long, T> > Entries;\n    CKeyPairCompareLess<long, T> Compare;'),('    void Add(const long& key, const CRegisteredMusicEntry& value)','    void Add(const long& key, const T& value)'),
 ('Entries.push_back(CRegisteredMusicPair(key, value));','Entries.push_back(std::pair<long, T>(key, value));'),('SortRegisteredMusic(Entries','std::sort(Entries'),
 ('class CMusicManager { public:','''class CMusicManager { public:
    class CRegisteredMusicEntry { public:
        CWideString SrcFileName;          // +0x00
        CWideString DstFileName;          // +0x04
        float Gain;                       // +0x08
        float Offset;                     // +0x0C
        bool CacheToHD;                   // +0x10
        CRegisteredMusicEntry(const CWideString& src, const CWideString& dst, float gain, bool cache)
            : SrcFileName(src), DstFileName(dst), Gain(gain), Offset(0.0f), CacheToHD(cache) {}
        CRegisteredMusicEntry(const CRegisteredMusicEntry& o)
            : SrcFileName(o.SrcFileName), DstFileName(o.DstFileName), Gain(o.Gain), Offset(o.Offset), CacheToHD(o.CacheToHD) {}
    };'''),('    CRegisteredMusicMap RegisteredMusic;','    CRegisteredMusicMap<CRegisteredMusicEntry> RegisteredMusic;'))
T('006bf7f0',d('CTCBUYABLEHOUSE_HASMULTIPLEDRESSLEVELS_ONE')+i('CTCBuyableHouse')+'''
class CDefPointeeBase { public:           // the house definition, seen through the pointer that CTCBuyableHouse holds
    char pad0[0x28];
    int* first;                           // +0x28 the dress levels
    int* last;                            // +0x2c
};

bool CTCBuyableHouse::HasMultipleDressLevels() const
{
    const CDefPointeeBase* def = PDef_Object;
    if (def != 0) {
        unsigned int count = (unsigned int)(def->last - def->first);
        if (count > 1)
            return true;
    }
    return false;
}
''')
T('006bfb10','#include "fable_compiler.h"\n'+d('CCHARSTRING CTHING CTHING_GETTC_EXPANDED CTHING_HASTC_FORCEINLINE CTCBASE DEF_CLASS_BASE CINTELLIGENTPOINTER STLP_LIST CTCBUYABLEHOUSE CTCBUYABLEHOUSE_FRAMEUPDATE CTCVILLAGE CTCVILLAGE_PEEKVILLAGEPEOPLE')+i('fable_string.h stlport/fable_containers.h CThing CTCBuyableHouse CTCVillage CTCVillageMember')+'''
class HasBuildingAsWork { public: HasBuildingAsWork(const CThing& building) : Building(&building) {} const CThing* Building; };
class HasBuildingAsHomeOrWork { public: HasBuildingAsHomeOrWork(const CThing& building) : Building(&building) {} const CThing* Building; };
namespace std {
template <class I, class P> long __stdcall count_if(I first, I last, P pred);           // 0x006C1C70, 0x006600EC
}

bool CTCBuyableHouse::IsHouseBeingUsed(bool as_workplace) const
{
    const CTCVillageMember* member;
    if (ParentThing->PeekTC(TCI_VILLAGE_MEMBER, &member)) {
        const CTCVillage* village = member->GetPVillage();
        if (village) {
            const std::list<CIntelligentPointer<CThingAICreature> >& people = village->PeekVillagePeople();
            long count;
            if (as_workplace)
                count = std::count_if(people.begin(), people.end(), HasBuildingAsWork(*ParentThing));
            else
                count = std::count_if(people.begin(), people.end(), HasBuildingAsHomeOrWork(*ParentThing));
            if (count > 0)
                return true;
        }
    }
    return false;
}
''')
E('006c1c70',('template <class T> struct _List_iterator {','template <class T> struct _Const_traits;\ntemplate <class T, class Traits> struct _List_iterator {'),('    T& operator*()','    const T& operator*()'),(re.compile(r'std::_List_iterator<CIntelligentPointer<CThingAICreature> >'),'std::_List_iterator<CIntelligentPointer<CThingAICreature>, std::_Const_traits<CIntelligentPointer<CThingAICreature> > >'))
E('006c6010',(B('struct CDeedOwner_006c6010 {','};\n'),''),('#define FABLE_RETAIL_POST_DEED_PASS29\n','#define FABLE_RETAIL_POST_DEED_PASS29\n#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_PUTWEAPONAWAY\n#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_REMOVEDEEDSTILLSEARCHINGFORWITNESSES_ONE\n'),
 ('void CDeedOwner_006c6010::ClearDeed()','void CTCHeroOpinionDeedLog::PlayerPutWeaponAway()'),('reinterpret_cast<CTCHeroOpinionDeedLog*>(this)->CTCHeroOpinionDeedLog::',''),('m_deedIndex','WeaponOutDeedHandle'))

T('006b7c10',d('FABLE_STLP_OUTOFLINE_UNINIT_FILL_N')+i('stlport/fable_containers.h')+'''class CGameMapCell { public:
    unsigned char AtmosThemes[3];                            // +0x0
    unsigned char AtmosBlends[2];                            // +0x3
    signed char   SoundTheme;                                // +0x5
    unsigned char Music;                                     // +0x6
};
template CGameMapCell* __fastcall std::__uninitialized_fill_n(CGameMapCell*, unsigned int, const CGameMapCell&, const std::__false_type&);
''')
