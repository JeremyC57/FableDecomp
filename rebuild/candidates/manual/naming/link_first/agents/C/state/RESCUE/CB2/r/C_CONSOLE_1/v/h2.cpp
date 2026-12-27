#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#include "engine/CConsole.h"
typedef std::pair<const CCharString, CCountedPointer<CConsoleInputBase> > TInput;
typedef std::_Rb_tree<CCharString, TInput, std::_Select1st<TInput>, std::less<CCharString>, std::allocator<TInput> > TInputs;
template std::_Rb_tree_node<TInput>* TInputs::_M_find<CCharString>(const CCharString&) const;
