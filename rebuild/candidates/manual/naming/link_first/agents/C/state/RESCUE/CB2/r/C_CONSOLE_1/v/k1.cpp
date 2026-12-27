#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY
#include <new>
#include "engine/CConsoleCommandLine.h"

namespace {
void EmitTextConstructor(void* where, const CCharString& entry) { new (where) CConsoleCommandLine(entry); }
}
