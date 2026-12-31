// CEngineStaticMapFileBlockManager::~CEngineStaticMapFileBlockManager() -- destructor of the static-map file-block manager: clear and free the Blocks map's tree (releasing each block's LoadingData), then release AsyncBankEntry
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B443B0, 106 bytes (+6 int3), __fastcall, no arguments.
// Leaf: ??1CEngineStaticMapFileBlockManager@@QAE@XZ
// Identity: Ego_r.pdb / FableWin.pdb name sets ??1CEngineStaticMapFileBlockManager@@QAE@XZ; struct_layouts_egor
//   CEngineStaticMapFileBlockManager {CCountedPointer<CBankFileAsyncEntry> AsyncBankEntry +0, map<long, CFileBlock> Blocks
//   +8} and CEngineMap::FileBlockManager at +0x44 (68): the only caller is the CEngineMap destructor 0x00B42A90, which runs
//   CEngineStaticMapFileBlockManager::Reset 0x00BE05D0 and then this on its member at +0x44. The ctor is the landed
//   CEngineStaticMapFileBlockManager::CEngineStaticMapFileBlockManager 0x00B44370. Map value = pair<const long, CFileBlock>
//   with CFileBlock {RefCount +0, LowPriority +4, CCountedPointer<CBankFileAsyncData> LoadingData +8} (Ego_r), i.e. the
//   counted pointer at node+0x1C. The catalog names CCountedResourceMap / CBankFileEntryUpdateData were descriptive /
//   propagated.
// Callees: the tree's recursive _M_erase 0x00B441F0 (releases each node's LoadingData at node+0x1C/+0x20 and frees the
// node), free 0x00BFEA14 (the head node), the count block's destroy function (`call [blk+4]`, the object in ecx:
// __fastcall), operator delete 0x00BFE9BC (the count block).
// Layout (by use): a CCountedPointer {Data, Info} at +0; the STLport map {header, node count} at +8 (node: colour, parent
// +4, left +8, right +0x0C, then the value).
// Shape: members destroyed in reverse order, both destructors inline. The map destructor (a non-empty map is
// cleared: _M_erase(root), then left/parent/right of the head reset and the size zeroed -- the head re-read
// for each store -- then the head freed when non-null); the counted pointer's release re-reads the block
// after the decrement and before the delete, and both of its words are cleared at the end.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY   // map<long, CFileBlock>::_M_erase is the row 0x00B441F0: only declared here
#include "engine/CEngineStaticMapFileBlockManager.h"

CEngineStaticMapFileBlockManager::~CEngineStaticMapFileBlockManager()
{
}
