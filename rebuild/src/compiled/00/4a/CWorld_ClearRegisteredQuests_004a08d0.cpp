// CWorld::ClearRegisteredQuests() -- empty the world's registered-quest, initial-active-quest and active-test-quest lists (STLport clear() = erase(begin(), end()) on each)
// Leaf: ?ClearRegisteredQuests@CWorld@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004A08D0, 112 bytes, plain `ret` (__fastcall, this -> esi; the `push ecx`
//   frame word holds the two empty tag temporaries in its top byte). PDB name ?ClearRegisteredQuests@CWorld@@QAEXXZ.
// Callees: 0x0043336A vector<CCharString>::erase(iterator, iterator) (out of line, __fastcall; twice), 0x004AA580
//   __copy<CTestQuest*> (__fastcall first/last, then result, the random_access_iterator_tag reference and the null
//   distance-type pointer; ret 0Ch), 0x004ABD90 __destroy_aux<CTestQuest*> (__fastcall first/last + the __false_type
//   reference).
// Caller: CWorld::LoadQuestsFromFile 0x004A0D90 (`if (clear) ClearRegisteredQuests();`).
// Layout (retail, STLport 12-byte vectors): InitialActiveQuests CArray<CCharString> +0xAC, RegisteredQuests
//   vector<CCharString> +0xB8, ActiveTestQuests vector<CTestQuest> +0xC4. The generated engine/CWorld.h carries the
//   Ego_r.pdb offsets of the debug build's 16-byte Dinkumware vectors (+0xAC / +0xBC / +0xCC), so the three lists are
//   modelled locally at their retail offsets. CTestQuest = Ego_r.pdb 28-byte record (QuestName, HSPName, ColourIndex,
//   DisplayName, IniFile, OutiFile, QuestCardDefName); the 0x004AA580 copy's operator= / dword pattern matches it (its
//   propagated `pair<CCharString, CPersistInfo>` label is a byte-identical twin).
// Shape: `RegisteredQuests.clear(); InitialActiveQuests.clear(); ActiveTestQuests.clear();` -- the CCharString
//   vectors call their out-of-line erase, the CTestQuest vector's STLport erase is inlined (`pointer i =
//   __copy(last, _M_finish, first, random_access_iterator_tag(), (int*)0); _Destroy(i, _M_finish); _M_finish = i;`
//   with `_Destroy` = `__destroy_aux(first, last, __false_type())`); the empty tags need user constructors.
// NF48 (round 7): RegisteredQuests / InitialActiveQuests are STLport 4.6.2 std::vector<CCharString> / CArray<CCharString> from the shared
// stlport/fable_containers.h and engine/CArray.h (a local CCharStringVector stand-in and a local CArray before): clear() is the
// header's inline erase(begin(), end()) over the out-of-line vector<CCharString>::erase(iterator, iterator) 0x0043336A
// (FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE). The row's CTestQuestVector keeps its inline STLport erase (retail expands that one)
// over the header's __copy, kept out of line as the __fastcall COMDAT 0x004AA580 (FABLE_RETAIL_STLP_COPY_NOINLINE), and the
// declaration-only __fastcall __destroy_aux 0x004ABD90 (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL); the local namespace-std
// tag / __copy / __destroy_aux declarations are gone.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/CTestQuest.h"

// vector<CCharString>::clear 0x00485FE8 is a size copy in Fable.exe.
namespace std {
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline void vector<CCharString>::clear() { erase(begin(), end()); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
using std::random_access_iterator_tag;
using std::__false_type;

struct CTestQuestVector {
    CTestQuest* _M_start;
    CTestQuest* _M_finish;
    CTestQuest* _M_end_of_storage;
    CTestQuest* erase(CTestQuest* __first, CTestQuest* __last)
    {
        CTestQuest* __i = std::__copy(__last, _M_finish, __first, random_access_iterator_tag(), (int*)0);
        std::__destroy_aux(__i, _M_finish, __false_type());
        _M_finish = __i;
        return __first;
    }
    void clear() { erase(_M_start, _M_finish); }
};

#include "engine/CWorld.h"
#include "engine/CQuestManager.h"
#include "engine/CAFile.h"
#include "engine/CStringParser.h"
#include "fable_string.h"
#include <string.h>

void CWorld::ClearRegisteredQuests()
{
    RegisteredQuests.clear();
    InitialActiveQuests.clear();
    ((CTestQuestVector&)ActiveTestQuests).clear();
}