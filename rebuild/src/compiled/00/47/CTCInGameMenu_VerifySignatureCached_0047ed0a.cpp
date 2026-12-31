// CTCInGameMenu::VerifySignatureCached(const CWideString& filename) -- memoised save-file signature check: answer from the Signatures cache, else CUserProfileManager::VerifySignature and remember the result
// Leaf: ?VerifySignatureCached@CTCInGameMenu@@QAE_NABVCWideString@@@Z
// Retail: Fable.exe @ 0x0047ED0A, 108 bytes, `ret 4`. Ego_r.pdb names it ?VerifySignatureCached@CTCInGameMenu@@QAE_NABVCWideString@@@Z
// (egor_pdb_names.tsv) and FableWin.pdb carries the same symbol. The label CUserProfileManager::ValidateSaveFile is
// wrong: every caller is a CTCInGameMenu method (ConstructSaveGameFileDescription 0x0047EEE4, OpenInGameMenuPC 0x004804DE).
// Body: i = cache.find(filename) (STLport _M_find 0x004856CD); if i != end() return (*i).second (node +0x14). Else
// valid = VerifySignature(filename) (0x00409730, Ego_r.pdb ?VerifySignature@CUserProfileManager@@SI_NABVCWideString@@@Z,
// static __fastcall); cache.insert(make_pair(filename, valid)) -- the pair<CWideString,bool> temp (CWideString copy ctor
// 0x0099B720) is converted to value_type by the out-of-line pair converting ctor 0x00485125, then insert_unique
// 0x00485E5C (pair<iterator,bool> result in the frame); both CWideString temps die through 0x0099B510; return valid.
// Layout: CTCInGameMenu::Signatures, map<CWideString,bool>. Ego_r.pdb puts it at +0x100; retail has it at +0xe0. The twin
// NUISystem::CFrontEndManager::VerifySignatureCached 0x005957D9 is byte-identical except Signatures +0xc4 (PDB +0xd8).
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
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
#define FABLE_RETAIL_CTCINGAMEMENU_OPENMENU
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInGameMenu.h"
#define FABLE_RETAIL_CUSERPROFILEMANAGER_LOAD
#include "engine/CUserProfileManager.h"

bool CTCInGameMenu::VerifySignatureCached(const CWideString& filename)
{
    std::map<CWideString, bool>::iterator i = Signatures.find(filename);
    if (i != Signatures.end())
        return (*i).second;
    bool valid = CUserProfileManager::VerifySignature(filename);
    Signatures.insert(std::make_pair(filename, valid));
    return valid;
}
#pragma optimize("y", on)   // the template instances below the row are compiled without a frame, as their homes are
