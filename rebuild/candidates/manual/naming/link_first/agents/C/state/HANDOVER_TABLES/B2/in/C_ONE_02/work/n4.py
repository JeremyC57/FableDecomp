from newtext import *
from ed import ed
S0='w/C_ONE_02'
def e(a,*s): ed(S0,a,*s,base='stage')
def h(a,*s): ed(S0,a,*s,base='head')
def d(*L): return ''.join('#define FABLE_RETAIL_%s\n'%x for q in L for x in q.split())
def i(*L): return ''.join('#include "%s"\n'%(x if '/' in x or x.startswith('fable') or x.startswith('rebuild') else 'engine/%s.h'%x) for q in L for x in q.split())
e('00810f30',('NENTITYEVENTS_CEVENTHITBASE_GETBUILDUPTIME_ONE\n','NENTITYEVENTS_CEVENTHITBASE_GETBUILDUPTIME_ONE\n#define FABLE_RETAIL_CHITPARAMETERS_GETSHOTBUILDUPTIME_ONE\n'),('PHitParams->ShotBuildupTime','PHitParams->GetShotBuildupTime()'))
e('0086bde0',('#define FABLE_RETAIL_STLP_VECTOR\n','#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_CVECTORMAP_CTOR\n'))
for a in('0079f680','007c8660'): e(a,('#define FABLE_RETAIL_CTCBASE\n','#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CTCBASE\n'),('#include "fable_string.h"\n',i('fable_string.h stlport/fable_containers.h ETCInterfaceType EHeroAbility CThing CTCBase')))
R('008709f0','''CSmallVector<CThingComponentSet::CEntry, 8>::erase(CThingComponentSet::CEntry* position) -- move the other entries into an array one shorter; returns the place after the removed entry
Retail: Fable.exe (TLC, VC7.1) @ 0x008709F0.
Callees: operator new[] (import thunk 0x00BFEB22), operator delete[] (0x00BFEB1C).
Layout: pointer +0, signed-byte size +4; an entry is 9 bytes, packed.''','''#include <new>
void* __cdecl operator new[](unsigned int size);
'''+d('CCHARSTRING CDEFSTRINGTABLE CTHINGCOMPONENTSET_ENTRIES CSMALLVECTOR_ERASE_ONE')+i('fable_string.h CThingComponentSet')+'''
inline CThingComponentSet::CEntry::CEntry() : DriverType(0), Override(false) { }

template <class T, long N> T* CSmallVector<T, N>::erase(T* position)
{
    T* next = new T[Size - 1];
    int index = position - Start;
    for (int i = 0; i < index; ++i)
        next[i] = Start[i];
    for (int j = index + 1; j < Size; ++j)
        next[j - 1] = Start[j];
    int old_size = Size;
    delete [] Start;
    Start = next;
    Size = (signed char)(old_size - 1);
    if (index > Size)
        return next + Size;
    return next + index;
}

template CThingComponentSet::CEntry* CSmallVector<CThingComponentSet::CEntry, 8>::erase(CThingComponentSet::CEntry*);
''')
TW='NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight'
R('00885ed0','''std::__copy over CEnvironmentThemePriorityStackEntry::CThemeWeight (12 bytes, random access) -- counted forward copy, returns the advanced result
Retail: Fable.exe (TLC, VC7.1) function @ 0x00885ED0, length 74 bytes.
Form: as row 0x0074CA20 (the same template function), the types as in row 0x00885CE0.''',d('CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS')+i('stlport/fable_containers.h CEnvironmentThemePriorityStackEntry')+'''
typedef %s CThemeWeight;
template CThemeWeight* __fastcall std::__copy(const CThemeWeight*, const CThemeWeight*, CThemeWeight*, const std::random_access_iterator_tag&, int*);
'''%TW)
R('008b0640','''CCombatSequenceBase::Stop() -- not running any more, back to the first action, then OnStop
Retail: Fable.exe (TLC, VC7.1) @ 0x008B0640.''',d('CCOMBATSEQUENCEBASE CCOMBATSEQUENCEBASE_VIRTUALS CCOMBATSEQUENCEBASE_STOP_ONE')+i('stlport/fable_containers.h CCombatSequenceBase')+'''
void CCombatSequenceBase::Stop()
{
    Running = false;
    CurrentActionIndex = 0;
    OnStop();
}
''')
R('00940bd0','''CAIStateGroup_KidWatchHopscotch::OnActivate() -- count the activation and remember its frame
Retail: Fable.exe (TLC, VC7.1) @ 0x00940BD0. Callees: CAIStateGroupBase::PeekWorld @ 0x008FCFA0 (its result is not used: GetFrame is static), CWorld::GetFrame @ 0x0049D870.''',d('CAISTATEGROUPBASE CAISTATEGROUPBASE_MEMBERS CAISTATEGROUPBASE_PEEK CAISTATEGROUPBASE_PEEK_PROTECTED CINTELLIGENTPOINTER CCHARSTRING CWORLD')+i('CIntelligentPointer CWorld CAIStateGroup_KidWatchHopscotch')+'''
void CAIStateGroup_KidWatchHopscotch::OnActivate()
{
    ++ActivationCount;
    StartFrame = PeekWorld().GetFrame();
}
''')
VS=d('CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING CTHING_GETTC_EXPANDED CINTELLIGENTPOINTER CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CAISTATEGROUPBASE CAISTATEGROUP_VERSUSENEMYBASE CAISTATEGROUP_VERSUSSCORPIONKING CTCENTITYEVENTS CTCENTITYEVENTS_HASEVENTOFTYPE')
R('00963810','''CAIStateGroup_VersusScorpionKing::FindChargeEvent() -- true while the live target has a CREATURE_CHARGING event
Retail: Fable.exe (TLC, VC7.1) function @ 0x00963810, length 108 bytes. Its only caller is IsScorpionChargingAtMe 0x00963880.
Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls on PTargetThing, +0x14), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020
(inside the expanded GetTC), CTCEntityEvents::HasEventOfType @ 0x00811340.
Shape: the two-exit `mov al,1` / `xor al,al` tail.''',VS+i('fable_string.h CThing CTCBase CThingCreatureBase CThingAICreature CIntelligentPointer CTCEntityEvents CAIStateGroupBase CAIStateGroup_VersusEnemyBase CAIStateGroup_VersusScorpionKing')+'''
bool CAIStateGroup_VersusScorpionKing::FindChargeEvent()
{
    if (PTargetThing.Get() && !PTargetThing.Get()->IsDead()) {
        CTCEntityEvents* events;
        if (PTargetThing.Get()->GetTC(TCI_ENTITY_EVENTS, &events) && events->HasEventOfType(NEntityEvents::EVENT_CREATURE_CHARGING))
            return true;
    }
    return false;
}
''')
R('00968230','''CAIStateGroup_TavernKeeper::WalkToPoint(const C3DVector& point, const CRightHandedSet& orientation) -- while the pub and bar live: walk to the point (retrying while in progress), then turn to look along the point's forward axis; true when both finished
Retail: Fable.exe (TLC, VC7.1) function @ 0x00968230, length 368 bytes (`ret 8`).
Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PBar +0x1c, PPub +0x24), CAIStateGroupBase::AIAction_MoveToPos @ 0x0097EC00 /
AIAction_LookAtPos @ 0x0097D580 (C3DVector by value), CThingPhysical::PeekPos @ 0x006A4D00.
Shape: the constant 1 lives in ebx (bool pushes and the dead-bit tests); the look target is `forward + position` with the forward copied through C3DVector's
copy constructor and the sum built by a three-float constructor (Z first).''','''#include "fable_compiler.h"
'''+d('CCHARSTRING CDEFSTRINGTABLE DEF_CLASS_BASE BASE_OBJECT CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CINTELLIGENTPOINTER CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN CINTELLIGENTPOINTER_COMPARE_NULL_INT CAISTATEGROUPBASE CAISTATEGROUPBASE_MEMBERS CAISTATEGROUPBASE_GETCREATURE CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUP_TAVERNKEEPER CAISTATEGROUP_TAVERNKEEPER_RECEIVEPAYMENT CAIBRAIN_GETCREATURE CWORLD C3DVECTOR IS_THING_ALIVE')+i('fable_string.h EAIAction C3DVector CThingAICreature CAIStateGroup_TavernKeeper CAIBrain CWorld ThingAlive')+'''
bool CAIStateGroup_TavernKeeper::WalkToPoint(const C3DVector& point, const CRightHandedSet& orientation)
{
    EAIActionReturn result;
    do {
        if (!IS_THING_ALIVE(PPub) || !IS_THING_ALIVE(PBar))
            return false;
        bool reached;
        result = AIAction_MoveToPos(ACTION_REPEAT_CALLBACK, point, reached, AI_MOVEMENT_WALKING, true, true, 0, true, 0.0f);
    } while (result == AI_ACTION_IN_PROGRESS);
    if (result != AI_ACTION_FINISHED)
        return false;
    C3DVector forward = orientation.Forward;
    C3DVector look = forward + GetCreature().PeekPos();
    do {
        if (!IS_THING_ALIVE(PPub) || !IS_THING_ALIVE(PBar))
            return false;
        result = AIAction_LookAtPos(ACTION_REPEAT_CALLBACK, look, 0x11, 0.01f);
    } while (result == AI_ACTION_IN_PROGRESS);
    return result == AI_ACTION_FINISHED ? true : false;
}
''')
R('00984b40','''CAIStateGroup_OpinionReactionRoot::CommentToSelfIsRunnable() -- the thing reacted to is a live hero more than 3 m away
Retail: Fable.exe (TLC, VC7.1) @ 0x00984B40, 158 bytes. The address is only referenced by the static initialiser of the opinion-reaction type table
(`mov esi,984B40h` at 0x01222924, stored into the OPINION_REACTION_TYPE_COMMENT_TO_SELF row @ 0x013BBC30).
Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (ThingReactingTo at the unaligned +0x6b, four times through one `lea esi,[edi+6Bh]`), CThing::GetPos @ 0x004C73D0 (twice).
Shape: the three guards are nested ifs so they share the trailing `xor al,al`; the creature is read before the target is fetched; the three differences stay
on the FPU stack; the length is an inline sqrt and the `> 3.0f` result comes back as `mov eax,1` / `xor eax,eax`.''',d('CCHARSTRING DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CINTELLIGENTPOINTER CAISTATEGROUPBASE CAISTATEGROUPBASE_MEMBERS CAISTATEGROUPBASE_GETCREATURE CAIBRAIN_GETCREATURE C3DVECTOR CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO CAISTATEGROUP_OPINIONREACTIONROOT_COMMENTTOSELFISRUNNABLE_ONE')+i('fable_string.h C3DVector CThingAICreature CIntelligentPointer CAIBrain CAIStateGroup_OpinionReactionRoot')+'''
bool CAIStateGroup_OpinionReactionRoot::CommentToSelfIsRunnable()
{
    if (ThingReactingTo.Get() != 0) {
        if (!ThingReactingTo.Get()->IsDead()) {
            if (ThingReactingTo.Get()->HasTC(TCI_HERO_OPINION_DEED_LOG)) {
                const CThing& creature = GetCreature();
                CThing* target = ThingReactingTo.Get();
                return (target->GetPos() - creature.GetPos()).Magnitude() > 3.0f;
            }
        }
    }
    return false;
}
''')
R('0098b280','''CShaderRenderManager::UnregisterVertexShaderConstantLayouts() -- keep only the null layout, and make it the current one
Retail: Fable.exe (TLC, VC7.1) function @ 0x0098B280.
Callees: std::vector<const CVertexShaderConstantLayout*>::resize @ 0x0098D870.''',d('STLP_VECTOR STLP_VECTOR_RESIZE_OUTOFLINE')+i('CShaderRenderManager')+'''
void CShaderRenderManager::UnregisterVertexShaderConstantLayouts()
{
    CurrentVSConstantLayoutIndex = -1;
    VertexShaderConstantLayouts.resize(1, 0);
    VertexShaderConstantLayouts[0] = &NullConstantLayout;
    CurrentVSConstantLayout = &NullConstantLayout;
}
''')
R('00993f60','''CDataOutputStream::WritePixelFormat(const CPixelFormat& format) -- the 6-byte description of the format
Retail: Fable.exe (TLC, VC7.1) function @ 0x00993F60, length 41 bytes.
Callees: CPixelFormat::GetInit @ 0x009E3870 (returned through a hidden pointer), then the stream's virtual slot 4, Write(const void*, long).''',d('CDATAOUTPUTSTREAM CDATAOUTPUTSTREAM_WRITEPIXELFORMAT_ONE CPIXELFORMAT_FLAT_GETINIT')+i('CDataOutputStream CPixelFormat CPixelFormatInit')+'''
void CDataOutputStream::WritePixelFormat(const CPixelFormat& format)
{
    CPixelFormatInit init = format.GetInit();
    Write(&init, sizeof(init));
}
''')
R('00995eb0','''CDataOutputStream::Write(const CMemoryDataOutputStream& stream) -- write the memory stream's bytes through the virtual Write(const void*, long)
Retail: Fable.exe (TLC, VC7.1) function @ 0x00995EB0, length 42 bytes.
Shape: PeekData and GetLength (0x00995E70, 0x00994B40) are expanded: the first byte's address, or the array's own address when it is empty
(`sub esi,edx ; jne ; mov edx,eax`), and the length `end - begin`. They are ordinary functions of the same retail file, so the row reads the array itself.''',d('CDATAOUTPUTSTREAM CDATAOUTPUTSTREAM_WRITESTREAM')+i('CDataOutputStream CMemoryDataOutputStream CArray')+'''
void CDataOutputStream::Write(const CMemoryDataOutputStream& stream)
{
    const CArray<char>& data = reinterpret_cast<const CArray<char>&>(stream.Data);
    Write(data.size() != 0 ? (const void*)data.begin() : (const void*)&data, data.size());
}
''')
R('009b77b0','''std::__push_heap over std::pair<unsigned long, CDefinitionManager::CDefClassInfo> -- percolate a class entry up a max-heap ordered by its CRC key, then destroy the by-value argument
Retail: Fable.exe @ 0x009B77B0, 192 bytes incl. int3 padding. Callees: CCharString::operator= 0x0099EFB0, CArray<unsigned long>::operator= 0x0045BC09,
free 0x00BFEA14, CCharString::~CCharString 0x0099EAE0.
Shape: STLport's __push_heap (`hole > top` test, rotated loop) over a 24-byte element (`lea eax,[edi+edi*2]` * 8): unsigned long key +0, CDefClassInfo +4
(CCharString Name, AllocFunc, CArray<unsigned long> GlobalIndices); the key test is unsigned (`jae`). /Gr: first=ecx, hole=edx; `ret 20h`.''','#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n#include "engine/CArray.h"\n'+d('CCHARSTRING CDEFSTRINGTABLE CDEFSTRING_CTOR_SETSTRING CSYMBOLMAP DEF_CLASS_BASE CDEFPOINTER_POINTER_CTOR_ADOPT CRESOURCELIST CRESOURCE CDEFINITIONMANAGER CDEFINITIONMANAGER_INSTANTIATEDEF CDEFINITIONMANAGER_CDEFCLASSINFO_NAMED')+i('fable_string.h CDefString CDefClassBase CDefinitionManager')+'''
template <class K, class V> class CKeyPairCompareLess { public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
typedef std::pair<unsigned long, CDefinitionManager::CDefClassInfo> CDefClassInfoPair;   // 24 bytes
typedef CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInfo> CDefClassInfoLess;

namespace std {
template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __push_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __topIndex, _Tp __val, _Compare __comp)
{
    for (_Distance __parent = (__holeIndex - 1) / 2; __holeIndex > __topIndex && __comp(*(__first + __parent), __val); __parent = (__holeIndex - 1) / 2) {
        *(__first + __holeIndex) = *(__first + __parent);
        __holeIndex = __parent;
    }
    *(__first + __holeIndex) = __val;
}
}
template void __fastcall std::__push_heap(CDefClassInfoPair*, int, int, CDefClassInfoPair, CDefClassInfoLess);
''')
e('009c8470',('struct BankFileAsync;\nstruct CBankFileAsyncData {CBankFileAsyncData(void*,unsigned long,BankFileAsync&);unsigned long Sizeof()const;};','#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF\n#include "engine/CBankFileAsyncData.h"\n'))
R('009cc350','''CBankFile::GetMaxEntryIndex() const -- the highest live entry index, -1 when there is none
Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC350.
Callees: CPackedUIntArray::operator[] @ 0x00A629F0 (through the expanded EntryExists, 0x009CC190).
Shape: walks down from Size-1 (signed: the `dec ; js` is the rotated `i >= 0` entry test); the 12-byte record offset is strength-reduced alongside the index
and the packed branch folds `!= 0` into `setne al`.''',d('CBANKFILE_FILENAMEINDICES CBANKFILE_ADDENTRYMULTIPLEFILES CBANKFILE_GETMAXENTRYINDEX_ONE CCHARSTRING CWIDESTRING')+i('CBankFile')+'''
long CBankFile::GetMaxEntryIndex() const
{
    long index;
    for (index = Size - 1; index >= 0; --index) {
        if (EntryExists(index))
            break;
    }
    return index;
}
''')
R('009fd1e0','''CGraphicDataBank::CGraphicHeader::Save(CDataOutputStream& stream) const -- the raw header, then the format's own description
Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD1E0.
Callees: the stream's virtual slot 4, Write(const void*, long) with 0x1c bytes, and CDataOutputStream::WritePixelFormat @ 0x00993F60.''',d('CDATAOUTPUTSTREAM CDATAOUTPUTSTREAM_WRITEPIXELFORMAT_ONE CCHARSTRING CGRAPHICDATABANK_GRAPHICHEADER_SAVE')+i('CDataOutputStream CGraphicDataBank')+'''
void CGraphicDataBank::CGraphicHeader::Save(CDataOutputStream& stream) const
{
    stream.Write(this, sizeof(*this));
    stream.WritePixelFormat(PixelFormat);
}
''')

h('008a80f0',("""class CThing;
struct CThingVector {                                   // STLport vector<CThing*> (malloc allocator)
    CThing** _M_start;
    CThing** _M_finish;
    CThing** _M_end_of_storage;
    CThingVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    ~CThingVector() { if (_M_start) free(_M_start); }
    bool empty() const { return _M_start == _M_finish; }
    unsigned long size() const { return _M_finish - _M_start; }
};
""",d('CTHING CTHING_GETTC_EXPANDED CTHING_GETSCRIPTTHING CTCBASE CINTELLIGENTPOINTER CCHARSTRING STLP_LIST CTCFOLLOWED')+i('fable_string.h CThing CTCFollowed')))
t=text(S0+'/'+src('008a80f0')).replace('\r','')
a=t.index('struct CTCBase_Retail;'); b=t.index('class CGameScriptInterface { public:'); a=t.rfind('\n',0,a)+1
x=t[:a]+t[b:]
# the comment lines right above the removed block
import re
x=x.replace('(CTCFollowed_Retail*)thing->GetInterface(0xbc)','(CTCFollowed*)&thing->GetTC(TCI_FOLLOWED)').replace('CTCFollowed_Retail* followed','CTCFollowed* followed').replace('CThingVector found','std::vector<CThing*> found')
x=x.replace('!thing->m_dead && thing->HasInterface(0xbc)','!thing->IsDead() && thing->HasTC(TCI_FOLLOWED)').replace('for (CThing** it = found._M_start; it != found._M_finish; ++it)','for (std::vector<CThing*>::iterator it = found.begin(); it != found.end(); ++it)')
open(S0+'/'+src('008a80f0'),'w',encoding='latin1',newline='').write(x)
