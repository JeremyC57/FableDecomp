#ifndef FABLE_TEST_FORMAT_MODEL
// Flags: /O2 /Oy /W3
// Leaf: ?FormatStringForArea@CPlayerGui@@SIXABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@@Z
#define FABLE_RETAIL_PLAYERGUI_FORMAT_STRING_PASS32
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C2DRECT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_VSTRINGWIDTH_INLINE
#define FABLE_RETAIL_CWSTRINGPARSER_READUNTIL
#define FABLE_RETAIL_CWSTRINGPARSER_INLINE_CTOR
#define FABLE_RETAIL_CWSTRINGPARSER_INIT
#include "engine/CPlayerGui.h"
#include "engine/C2DBoxF.h"
#include "engine/CFontBank.h"
#include "engine/CWParsedItem.h"
#include "engine/CWStringParser.h"

#endif

void FABLE_FASTCALL CPlayerGui::FormatStringForArea(const C2DBoxF& area, const CFontBank& font,
                                                    const CWideString& input_string, CWideString& output_string)
{
    long x = 0;
    CWStringParser parser(input_string);
    CWParsedItem parsed_item;
    while (parser.ReadAsStringUntilWhitespace(&parsed_item)) {
        long string_length = static_cast<long>(font.GetVStringWidth(parsed_item.GetString()));
        if (x + string_length < area.GetWidth()) {
            output_string += parsed_item.GetString();
            x += string_length;
            string_length = static_cast<long>(font.GetVStringWidth(L" "));
            if (x + string_length < area.GetWidth()) {
                output_string += L" ";
                x += string_length;
            } else {
                output_string += L"\n";
                x = 0;
            }
        } else {
            output_string += L"\n";
            x = static_cast<long>(string_length + font.GetVStringWidth(L" "));
            output_string += parsed_item.GetString() + L" ";
        }
        parser.SkipWhitespace();
    }
}
