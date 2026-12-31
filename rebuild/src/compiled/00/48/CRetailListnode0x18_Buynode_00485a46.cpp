// std::_Rb_tree<CWideString, pair<const CWideString, bool>, ...>::_M_create_node(const value_type& x) -- a new tree node with a copy of the value
// Leaf: ?_M_create_node@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVCWideString@@_N@std@@@2@ABU?$pair@$$CBVCWideString@@_N@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485A46, 33 bytes, `ret 4`. Its caller is _M_insert 0x00485BF0 of the same tree (CTCInGameMenu::Signatures).
// Callees: malloc 0x00BFEA0E, the pair's copy constructor 0x004853BD.
// Name: the STLport 4.6 form (_tree.h: protected, _Construct inlined); no PDB name set lists the instance.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef std::pair<const CWideString, bool> CSignature;
typedef std::_Rb_tree<CWideString, CSignature, std::_Select1st<CSignature>, std::less<CWideString>, std::allocator<CSignature> > CSignatureTree;
template std::_Rb_tree_node<CSignature>* CSignatureTree::_M_create_node(const CSignature&);
