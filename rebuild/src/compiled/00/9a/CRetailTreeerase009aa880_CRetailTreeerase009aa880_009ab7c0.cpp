// std::_Rb_tree of std::set<CWideString>::~_Rb_tree() -- clear, then free the header node
// Leaf: ??1?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@V?$allocator@VCWideString@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AB7C0.
// Identity: CBankFileManager::CreatedRetailBanks (+0x28, Ego_r.pdb): ~CBankFileManager 0x009A7B70 calls 0x009AA880 for it, which destroys a CWideString in each node.
// Order: VC7.1 writes a called function before its caller into the object, so of the two equal destructors over one _M_erase the lower address is
//   ~_Rb_tree and the higher one ~set (all landed pairs lie so; the higher one is the one with callers, for instance 0x004AD4A0, 0x007ADD50).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009AA880
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef CWideString Value;
typedef std::_Rb_tree<CWideString, Value, std::_Identity<Value>, std::less<CWideString>, std::allocator<Value> > Tree;
template Tree::~_Rb_tree();
