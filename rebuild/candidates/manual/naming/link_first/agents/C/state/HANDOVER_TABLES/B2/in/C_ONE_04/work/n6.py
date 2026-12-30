"""n6.py: classes that kit/local_models.py stops at, on shared headers (runs n1 to n5 before)"""
from n5 import *
import n5
cl('00b6d420',(re.search(r'struct CWaterSeaGenerator \{.*?\n\};\n',text(ST+src('00b6d420')).replace('\r',''),re.S)[0],'#include "engine/CWaterSeaGenerator.h"\n'),('class CMemoryDataInputStream;\n\n',''))
code('00be9140','#include "engine/CWaterSeaGenerator.h"\nCWaterSeaGenerator::CWaterSeaGenerator() { }\n')
def whole(a,t): open(ST+src(a),'w',encoding='latin1',newline='').write(t)
whole('00be9150','''// Leaf: ??1CWaterSeaGenerator@@QAE@XZ
#include "engine/CWaterSeaGenerator.h"
CWaterSeaGenerator::~CWaterSeaGenerator() { }
''')
whole('00c4bfa0','''// CRACBuffer::IsAligned(unsigned long value)  @ 0x00c4bfa0 -- is the value a multiple of the alignment
// Leaf: ?IsAligned@CRACBuffer@@QAE_NK@Z
// mov eax,[esp+4]; xor edx,edx; div [ecx+0xc]; mov eax,edx; neg;sbb;inc; ret 4
#include "libpk/CRACBuffer.h"

bool CRACBuffer::IsAligned(unsigned long value)
{
    return (value % m_alignment) == 0;
}
''')
whole('00c4bfc0','''// Leaf: ?GetAlignment@CRACBuffer@@QAEKXZ
#include "libpk/CRACBuffer.h"
unsigned long CRACBuffer::GetAlignment() { return m_alignment; }
''')
whole('00c4c030','''// CRACBuffer::IsAligned() const -- is (base - offset % alignment) a multiple of 4
// Leaf: ?IsAligned@CRACBuffer@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C030, 20 bytes.
// Shape: unsigned remainder (`xor edx,edx ; div`), subtraction from the first dword, and a test of the two low bits
// whose result is materialised as 0/1 in eax (`neg al ; sbb ; inc`).
#include "libpk/CRACBuffer.h"

bool CRACBuffer::IsAligned() const
{
    return (((unsigned long)m_pBase - m_offset % m_alignment) & 3) == 0;
}
''')
for a in ('00cdb530','00cdb730'):
    p=ST+src(a); t=text(p).replace('\r',''); t,k=re.subn(r'template <class T> class allocator;\ntemplate <class T, class A> class _List_base \{[^\n]*\n','',t); assert k==1,a
    t=t.replace('class CScriptThing;\nnamespace std {\n','class CScriptThing;\n#define FABLE_RETAIL_STLP_LIST_BASE_DECL_CLEAR_ONE\n#include "stlport/fable_list_base_decl.h"\nnamespace std {\n'); assert 'fable_list_base_decl' in t; whole(a,t)
cl('01224c30',('struct HWND__ { int unused; };   typedef HWND__* HWND;\n','#include "engine/Win32Types.h"\n'))
code('00e7fb80',NS+NI+'''#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CBOUNTYHUNTACTIVATIONCHECKER_ONE
#include "engine/NScript_CV_FishingCompetitionScript.h"
inline CScriptThing::~CScriptThing() { }

class NScript::CV_FishingCompetitionScript::CBountyHuntActivationChecker : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CV_FishingCompetitionScript& ParentClass;      // +0x14
    CQ_SunnyvaleMasterData* PMasterData;           // +0x18
private:
    virtual void Main();
    void RemoveFishermen();
};

void NScript::CV_FishingCompetitionScript::CBountyHuntActivationChecker::RemoveFishermen()
{
    if (Game->GetThingWithScriptName("FishCompOrganiser").IsAlive())
        Game->RemoveThing(Game->GetThingWithScriptName("FishCompOrganiser"), false, true);
    std::vector<CScriptThing> competitors;
    Game->GetAllThingsWithScriptName("FishCompCompetitor", competitors);
    long count = competitors.size();
    if (count != 0) {
        for (long i = 0; i < count; ++i) {
            if (competitors[i].IsAlive())
                Game->RemoveThing(competitors[i], false, true);
        }
    }
}
''')
p=ST+src('00da0e40'); t=text(p).replace('\r',''); i=t.index('extern "C" int __cdecl rand();'); j=t.index('// CScriptBase: the retail NScript model'); k=t.index('void NScript::CQ_MinionCampScript::GetRandomSpawnPoint(')
whole('00da0e40',t[:i]+'''extern "C" int __cdecl rand();                     // 0x00BFEB16
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// std::list: the shared STLport list, size() 0x00DA0ED0 called.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DECL
#include "stlport/fable_map.h"
'''+t[j:k]+'''void NScript::CQ_MinionCampScript::GetRandomSpawnPoint(const std::list<CScriptThing>& points, CScriptThing& out)
{
    if (points.empty())
        return;
    if (IsActiveThreadTerminating())
        return;
    unsigned int index = rand() % points.size();
    unsigned int i = 0;
    for (std::list<CScriptThing>::const_iterator it = points.begin(); it != points.end(); ++it, ++i) {
        if (IsActiveThreadTerminating())
            return;
        if (i == index) {
            if (IsActiveThreadTerminating())
                return;
            out = *it;
            return;
        }
    }
    if (IsActiveThreadTerminating())
        return;
}
''')
code('00c2a340','''#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE
#include "libpk/CGridCursorOwners.h"

CSequenceTrack* CGridCursorWorld::FindTrack(const CGridCellKey& key)
{
    if (Provider != 0 && !ProviderDisabled)
        return reinterpret_cast<CSequenceTrack*>(ByHandle.FindByKey(Provider->GetTrackId(key)));
    return 0;
}
''')
p=ST+src('00cb72a0'); t=text(p).replace('\r',''); i=t.index('class CScriptInfo;\n')
whole('00cb72a0',t[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptInfo.h"

struct SKeyedRecordValue {                          // 20 bytes: the CScriptInfo of the pair, under the name that this row's own symbol has
    long        m_00;                               // +0x00
    long        m_04;                               // +0x04
    CCharString m_value;                            // +0x08
    long        m_0c;                               // +0x0c
    bool        m_10;                               // +0x10
};
struct CStringKeyedRecordMap00cb72a0 {
    std::vector<std::pair<CCharString, CScriptInfo> > m_Pairs;                     // +0x00
    unsigned char      m_flag0C;                    // +0x0c
    bool               m_NeedsSort;                 // +0x0d
    void Add(const CCharString& key, const SKeyedRecordValue& value);
};

void CStringKeyedRecordMap00cb72a0::Add(const CCharString& key, const SKeyedRecordValue& value)
{
    m_Pairs.push_back(std::pair<CCharString, CScriptInfo>(key, reinterpret_cast<const CScriptInfo&>(value)));
    m_NeedsSort = true;
}
''')
p=ST+src('00d87cb0'); t=text(p).replace('\r',''); i=t.index('class CCharString { public:\n'); j=t.index('void NScript::CQ_HeroSoulsNostroScript::Main()\n')
b=t[j:].replace('QuestStartScreenShown','KickedOffQuestStartScreen').replace('PMasterData->NostroDefeated','MasterScriptData->CollectedSoulFromNostro')
whole('00d87cb0',t[:i].replace('PMasterData +0x44 (its bool +0x68 = Nostro defeated), QuestStartScreenShown +0x4D','MasterScriptData +0x44 (its CollectedSoulFromNostro +0x68), KickedOffQuestStartScreen +0x4D')+'''// Headers and entity classes as the landed CQ_HeroSoulsGuildmasterScript::Main 0x00D84D60.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_ENTITIES_ONE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HeroSoulsNostroScript.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
void __fastcall AddLogbookStoryEntryString(const CCharString& text);   // 0x00CBE960

namespace NScript {
#define FABLE_HSN_ENTITY(Name) \\
    class CQ_HeroSoulsNostroScript::Name : public CEntityScriptBase { \\
    public: \\
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HeroSoulsNostroScript&, CScriptDataBase*, const CScriptThing&); \\
    };
FABLE_HSN_ENTITY(CSummonerToKill)            // Alloc 0x00D88420
FABLE_HSN_ENTITY(CGuardNearGraveyardPath)    // Alloc 0x00D885E0
FABLE_HSN_ENTITY(CUndeadSoldier)             // Alloc 0x00D88EC0
FABLE_HSN_ENTITY(CNostro)                    // Alloc 0x00D892A0
FABLE_HSN_ENTITY(CSUMMONED_CREATURE)         // Alloc 0x00D890A0
#undef FABLE_HSN_ENTITY
}

'''+b)
# 6b clashes: homes whose body other landed objects expand from an inline definition stand inline too (pick-any); 00c19610 stands in the file of its caller
W0='// Fidelity: scaffolding, not retail. %s; this helper takes its address, so that the compiler writes it.\nnamespace {\n%s\n}\n'
def inl(a,head,why,helper):
    p=ST+src(a); t=text(p).replace('\r',''); assert t.count('\n'+head)==1,a; whole(a,t.replace('\n'+head,'\ninline '+head).rstrip('\n')+'\n\n'+W0%(why,helper))
inl('00c3d090','void CCodaContext::SetError(int error)\n{','Fable.exe expands SetError in functions of several files (0x00C33100, 0x00C3CEA0, 0x00C3DA60 ..), so it is inline','void (CCodaContext::*SetErrorAddress())(int) { return &CCodaContext::SetError; }')
inl('00c40f50','int __cdecl sal_gainToLevel(float amplitude)\n{','sal_gainToLevel is a pick-any function of three objects of the SDK\'s CODAApi.lib, so it is inline','int (__cdecl* GainToLevelAddress())(float) { return &sal_gainToLevel; }')
inl('00ed43d0','float NScript::CV_StatueMasterScript::GetAngleBasedOnTimeOfDay()\n{','GetAngleBasedOnTimeOfDay is an inline function of its class (FableWin.pdb: v_statuemaster.hpp 47-58)','float (NScript::CV_StatueMasterScript::*AngleAddress())() { return &NScript::CV_StatueMasterScript::GetAngleBasedOnTimeOfDay; }')
whole('00c19610','''// PKCTRAllocator::FreeAndClear(PKCTRRedblackNode**) -- frees the node with slot 0 of the allocator and clears the caller's pointer.
// Leaf: ?FreeAndClear@PKCTRAllocator@@QAEXPAPAUPKCTRRedblackNode@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19610.
// TU: PKCTRRedblackTree::Remove 0x00C19340 needs this body in sight (it keeps a local in a register), so both stand in its file, which is included below
//   with no code of its own (Option S).
#include "../src/compiled/00/c1/PKCTRRedblackTree_RemoveValue_00c19340.cpp"
''')
p=ST+src('00c26280'); t=text(p).replace('\r',''); assert t.count('FABLE_RETAIL_CSTREAMBUFFER_COVERS_ONE')==1; whole('00c26280',t.replace('FABLE_RETAIL_CSTREAMBUFFER_COVERS_ONE','FABLE_RETAIL_LIBPK_STREAM_BUFFER_COVERS'))      # the switch that C_NSOUND_3 landed
exec(open('n7.py').read())
exec(open('n8.py').read())
