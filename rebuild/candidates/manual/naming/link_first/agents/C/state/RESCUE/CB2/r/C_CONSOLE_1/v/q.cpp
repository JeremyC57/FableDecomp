// std::_Rb_tree::_M_find(const CCharString&) const, of map<CCharString, CCountedPointer<CConsoleInputBase> > -- the node with this key, or the header
// Leaf: ??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@1@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EED20, 112 bytes; returns the node.
// Identity: CConsole::GetRegisteredConsoleInput 0x009EB220 and RunCommandLine 0x009EB430 call it on RegisteredConsoleInputs, whose type stands in the PDBs
//   (engine/CConsole.h). The name is STLport 4.6's, stl/_tree.h: _M_find is a member template there; no PDB has it.
// Callee: CBasicString<char>::operator< 0x00429950, once per step (key of the node, k) and once at the end (k, key of the node found).
// Node: colour +0, parent +4, left +8, right +0xC, key +0x10, pointer +0x14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#include "engine/CConsole.h"

typedef std::pair<const CCharString, CCountedPointer<CConsoleInputBase> > TInput;
typedef std::_Rb_tree<CCharString, TInput, std::_Select1st<TInput>, std::less<CCharString>, std::allocator<TInput> > TInputsTree;
template std::_Rb_tree_node<TInput>* TInputsTree::_M_find<CCharString>(const CCharString&) const;
