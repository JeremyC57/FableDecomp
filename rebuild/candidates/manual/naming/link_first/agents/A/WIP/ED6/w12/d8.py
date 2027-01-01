"""w12/d8.py : 0x00787F29"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
SW='''FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE FABLE_RETAIL_CCHARSTRING_STARTSWITH FABLE_RETAIL_CBASICSTRING_COMPARE_BODY FABLE_RETAIL_CBASICSTRING_EQ_OUTOFLINE FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CDEFSTRINGTABLE FABLE_RETAIL_CTCBASE FABLE_RETAIL_CTHING FABLE_RETAIL_CTCTRAPBASE
FABLE_RETAIL_CWORLD FABLE_RETAIL_CWORLD_MESH_BANK FABLE_RETAIL_CWORLD_PEEKMESHBANK FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29'''.split()
out('00787f29','''// CTCMeleeTrap::InitialiseStrikeAnimation(const CAnimationEntry& entry) -- sets StrikeAnimation when one of the events of the animation starts with "STRIKE_START_" or is "COMBT_STRIKE_EVENT" / "COMBT_STRIKE_EVENT_2"
// Leaf: ?InitialiseStrikeAnimation@CTCMeleeTrap@@AAEXABVCAnimationEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00787F29, 370 bytes, `ret 4`; size code with a frame pointer, as the siblings of this file.
// Name: Ego_r.pdb. Caller: InitialiseAnimation 0x0078809B.
// Callees: NAnimationEvents::GetGameEventManager 0x006F90B0, CManager::GetEventNames 0x006F9B20, CTCBase::GetWorld 0x00686A70, CMeshDataBank::PeekAnimation 0x00A242C0 (result unused),
//   strncmp 0x00BFEAF8, CBasicString<char>::operator== 0x004A93C0 (it calls Compare 0x00411570), vector<CCharString>::~vector 0x00414EA0.
// Data (dynamic initializers in Ego_r.pdb and FableWin.pdb): the six names of the strike events 0x013BAC6C, 0x013BAC70, 0x013BAC78, 0x013BAC7C, 0x013BAC80, 0x013BAC84.
// Shape: the test for the end events has no effect; it leaves its last result in a dead byte (`mov [ebp+0Bh],al`). The bodies of operator== and Compare are
//   visible and stay calls, so VC7.1 knows that they write no memory.
'''+''.join('#define %s\n'%x for x in SW)+'''#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CAnimationEntry.h"
#include "engine/NAnimationEvents_CManager.h"
#include "engine/CMeshDataBank.h"
#include "engine/CWorld.h"
#include "engine/CTCMeleeTrap.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif

// The body of 0x004A93C0, a call here as in Fable.exe.
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
template<class T> bool CBasicString<T>::operator==(const CBasicString<T>& other) const
{
    if (StringLength != other.StringLength)
        return false;
    return !Compare(PData, other.PData);
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

extern const CCharString STRIKE_EVENT_START_IDENTIFIER;           // 0x013BAC6C
extern const CCharString STRIKE_EVENT_END_IDENTIFIER;             // 0x013BAC70
extern const CCharString STRIKE_EVENT_BEGIN_LEGACY;               // 0x013BAC78
extern const CCharString STRIKE_EVENT_END_LEGACY;                 // 0x013BAC7C
extern const CCharString SECONDARY_STRIKE_EVENT_BEGIN_LEGACY;     // 0x013BAC80
extern const CCharString SECONDARY_STRIKE_EVENT_END_LEGACY;       // 0x013BAC84

void CTCMeleeTrap::InitialiseStrikeAnimation(const CAnimationEntry& entry)
{
    long animation = entry.BankIndex;
    NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
    std::vector<CCharString> names;
    manager.GetEventNames(animation, names);
    StrikeAnimation = false;
    const CWorld& world = GetWorld();
    world.PeekMeshBank()->PeekAnimation(entry.BankIndex);
    for (std::vector<CCharString>::iterator it = names.begin(); it != names.end(); ++it) {
        if (it->StartsWith(STRIKE_EVENT_START_IDENTIFIER) || *it == STRIKE_EVENT_BEGIN_LEGACY || *it == SECONDARY_STRIKE_EVENT_BEGIN_LEGACY)
            StrikeAnimation = true;
        else if (it->StartsWith(STRIKE_EVENT_END_IDENTIFIER) || *it == STRIKE_EVENT_END_LEGACY || *it == SECONDARY_STRIKE_EVENT_END_LEGACY) {
        }
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)   // the template bodies used above are speed code, as at their homes
#endif
''')
