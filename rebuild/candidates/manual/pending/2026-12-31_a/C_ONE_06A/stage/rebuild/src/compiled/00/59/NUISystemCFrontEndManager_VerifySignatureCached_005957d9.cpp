// NUISystem::CFrontEndManager::VerifySignatureCached(const CWideString& filename) -- memoised save-file signature check: answer from the Signatures cache, else CUserProfileManager::VerifySignature and remember the result
// Leaf: ?VerifySignatureCached@CFrontEndManager@NUISystem@@QAE_NABVCWideString@@@Z
// Retail: Fable.exe @ 0x005957D9, 108 bytes, `ret 4`. FableWin.pdb has ?VerifySignatureCached@CFrontEndManager@NUISystem@@QAE_NABVCWideString@@@Z.
// The label CUserProfileManager_VerifyAndLoadProfile is wrong: every caller is a CFrontEndManager method
// (ConstructFileDescription 0x00595CC1, RefreshAvailableProfiles 0x00596CCE, DoPressStart 0x00599D5C). It is the byte twin of
// CTCInGameMenu::VerifySignatureCached 0x0047ED0A except for the map offset.
// Body: i = cache.find(filename) (STLport _M_find 0x004856CD); if i != end() return (*i).second (node +0x14). Else
// valid = VerifySignature(filename) (0x00409730, Ego_r.pdb ?VerifySignature@CUserProfileManager@@SI_NABVCWideString@@@Z,
// static __fastcall); cache.insert(make_pair(filename, valid)) -- the pair<CWideString,bool> temp (CWideString copy ctor
// 0x0099B720) is converted to value_type by the out-of-line pair converting ctor 0x00485125, then insert_unique
// 0x00485E5C (pair<iterator,bool> result in the frame); both CWideString temps die through 0x0099B510; return valid.
// Layout: NUISystem::CFrontEndManager::Signatures, map<CWideString,bool>. Ego_r.pdb puts it at +0xd8; retail has it at +0xc4.
// STLport _Rb_tree: header, node count, comparator; node value at +0x10.
// Opt: size TU with frame pointer (`push ebp / mov ebp,esp`, `leave`, unaligned entry). Retail inlines make_pair and the
// pair ctor (copy ctor straight into the frame pair, `valid` kept in bl). Under the size pragma VC7.1 calls both out of line,
// so they are __forceinline here. Plain inline gives 109v108, and the speed TU gives 116v108.
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#include "fable_string.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_CFRONTENDMANAGER_SAVEDGAMES
#include "engine/CFrontEndManager.h"
#define FABLE_RETAIL_CUSERPROFILEMANAGER_LOAD
#include "engine/CUserProfileManager.h"

bool NUISystem::CFrontEndManager::VerifySignatureCached(const CWideString& filename)
{
    std::map<CWideString, bool>::iterator i = Signatures.find(filename);
    if (i != Signatures.end())
        return (*i).second;
    bool valid = CUserProfileManager::VerifySignature(filename);
    Signatures.insert(std::make_pair(filename, valid));
    return valid;
}
#pragma optimize("y", on)   // the template instances below the row are compiled without a frame, as their homes are
