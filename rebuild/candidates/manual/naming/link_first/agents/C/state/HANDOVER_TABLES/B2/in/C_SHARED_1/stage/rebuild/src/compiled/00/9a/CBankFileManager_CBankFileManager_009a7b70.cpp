// CBankFileManager::~CBankFileManager() -- close every bank, then destroy the created-bank set, the base path, the bank alias map, the retail bank list and the bank map in reverse order, and the CBaseClass base
// Leaf: ??1CBankFileManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009A7B70, length 229 bytes. Called by the deleting destructor 0x009AC870 (slot 0
// of CBankFileManager's vtable 0x0129B018) and 0x0122A6A5 (static teardown).
// Callees: CBankFileManager::Close @ 0x009A7990 (landed), the tree erase helpers @ 0x009AA880 (CreatedRetailBanks),
//          @ 0x009AA830 (BankAliasMap) and @ 0x009AA7C0 (Banks), ~CWideString @ 0x0099B510,
//          the RetailBanks list clear @ 0x009AAE50, free @ 0x00BFEA14 (x4),
//          ~CBaseClass @ 0x0099A2E0 (tail jump).
// Layout: Ego_r.pdb CBankFileManager with the retail containers (as the landed Close 0x009A7990): Banks +0x04 (12-byte map),
// RetailBanks +0x10 (one-word list), UsingRetailBanks +0x14, BankAliasMap +0x18, BasePath +0x24, CreatedRetailBanks +0x28,
// FileVersion +0x34.
// Shape: the destructor body is Close(); every map destructor is inline (erase from the root when non-empty, reset the
// header through the re-read header pointer, free it), the zero kept in ebx; the list destructor is its out-of-line clear
// plus the inline header free.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CBANKFILEMANAGER
#define FABLE_RETAIL_CBANKFILEMANAGER_DTOR
#define FABLE_RETAIL_CBANKFILEMANAGER_BANKALIASMAP
#define FABLE_RETAIL_CBANKFILEMANAGER_CREATEDRETAILBANKS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "fable_retail_banks.h"

CBankFileManager::~CBankFileManager()
{
    Close();
}
