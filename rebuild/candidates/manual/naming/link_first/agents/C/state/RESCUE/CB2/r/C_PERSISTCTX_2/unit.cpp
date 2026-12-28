#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_CTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include <string.h>
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVectorGenericType.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/CPersistContext_TransferableSubComponentGenericType.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponentsGenericType.h"

CPersistContext::CPersistContext(CStringParser& parser, void (__fastcall* error_handler)(const CCharString&), bool use_defaults,
    const CDefinitionManager* pdef_manager, const CSymbolMap* psymbols, CCharString* pstring_to_clear)
{
    Init(parser, error_handler, use_defaults, pdef_manager, psymbols, pstring_to_clear);
}

void CPersistContext::Init(CStringParser& parser, void (__fastcall* error_handler)(const CCharString&), bool use_defaults,
    const CDefinitionManager* pdef_manager, const CSymbolMap* psymbols, CCharString* pstring_to_clear)
{
    Mode = MODE_LOAD_TEXT;
    PDefinitionManager = pdef_manager;
    PSymbolMap = psymbols;
    PParser = &parser;
    ErrorCallback = error_handler;
    PStringToClean = pstring_to_clear;
    UseDefaults = use_defaults;
    UseCRCCheck = false;
    Finished = false;
    SingleTransfer = false;
}

void CPersistContext::CleanOutLine(long start, long end)
{
    if (PStringToClean) {
        char* str = (char*)PStringToClean->GetAsCharArray();
        for (long c1 = start; c1 < end; ++c1) {
            if (str[c1] != '\n')
                str[c1] = ' ';
        }
    }
}

void CPersistContext::TransferVectorLoadText(const char* name, CPersistContext_TransferableVectorGenericType& vec)
{
    CStringParser parser(*PParser);
    long name_length = strlen(name);
    while (!Finished && parser.SkipPastWholeString(name)) {
        long text_start = parser.GetStringPos() - name_length;
        CCharString t = parser.ReadAsSymbol();
        if (t == ".") {
            t = parser.ReadAsString();
            if (t == "Add") {
                if (parser.ReadAsSymbol() == "(") {
                    long index = vec.Size();
                    vec.Resize(index + 1);
                    vec.TransferIn(*this, parser, index);
                    if (SingleTransfer)
                        Finished = true;
                    if (parser.ReadAsSymbol() == ")") {
                        if (parser.ReadAsSymbol() == ";")
                            CleanOutLine(text_start, parser.GetStringPos());
                        else
                            PersistError(parser, "Unable to find terminating semicolon.");
                    } else
                        PersistError(parser, "Unable to find terminating bracket.");
                } else
                    PersistError(parser, "Unable to find opening bracket.");
            } else if (t == "resize") {
                if (parser.ReadAsSymbol() == "(") {
                    long array_size;
                    CPersistTraits<long> int_traits;
                    int_traits.TransferIn(*this, parser, array_size);
                    if (parser.ReadAsSymbol() == ")") {
                        vec.Resize(array_size);
                        if (parser.ReadAsSymbol() == ";")
                            CleanOutLine(text_start, parser.GetStringPos());
                        else
                            PersistError(parser, "Unable to find terminating semicolon.");
                    }
                } else
                    PersistError(parser, "Unable to find opening bracket.");
            } else if (t == "clear") {
                if (parser.ReadAsSymbol() == "(") {
                    if (parser.ReadAsSymbol() == ")") {
                        if (parser.ReadAsSymbol() == ";") {
                            vec.Resize(0);
                            CleanOutLine(text_start, parser.GetStringPos());
                        } else
                            PersistError(parser, "Unable to find terminating semicolon.");
                    } else
                        PersistError(parser, "Unable to find terminating semicolon.");
                } else
                    PersistError(parser, "Unable to find opening bracket.");
            } else
                PersistError(parser, "Unknown command " + t);
        } else if (t == "[") {
            long array_index;
            CPersistTraits<long> int_traits;
            int_traits.TransferIn(*this, parser, array_index);
            if (array_index == vec.Size())
                vec.Resize(array_index + 1);
            if (array_index < vec.Size()) {
                if (parser.ReadAsSymbol() == "]") {
                    if (SingleTransfer)
                        Finished = true;
                    vec.TransferIn(*this, parser, array_index);
                    if (parser.ReadAsSymbol() == ";")
                        CleanOutLine(text_start, parser.GetStringPos());
                    else
                        PersistError(parser, "Unable to find terminating semicolon.");
                } else
                    PersistError(parser, "Unable to find terminating bracket.");
            } else
                PersistError(parser, "Out of bounds vector access");
        }
    }
}

void CPersistContext::TransferObjectLoadText(const char* name, CPersistContext_TransferableComponentGenericType& comp)
{
    CStringParser parser(*PParser);
    long name_length = strlen(name);
    while (!Finished && parser.SkipPastWholeString(name)) {
        long text_start = parser.GetStringPos() - name_length;
        comp.TransferIn(*this, parser);
        if (SingleTransfer)
            Finished = true;
        if (parser.ReadAsSymbol() == ";")
            CleanOutLine(text_start, parser.GetStringPos());
        else
            PersistError(parser, "Unable to find terminating semicolon.");
    }
}

void CPersistContext::TransferSubComponentLoadText(const char* name, CPersistContext_TransferableSubComponentGenericType& comp)
{
    bool found_something = false;
    long name_length = strlen(name);
    CStringParser parser(*PParser);
    while (!Finished && parser.SkipPastWholeString(name)) {
        found_something = true;
        long sub_text_start = parser.GetStringPos();
        long text_start = parser.GetStringPos() - name_length;
        long text_end = text_start;
        if (parser.SkipPastString(";"))
            text_end = parser.GetStringPos();
        else
            PersistError(parser, "Unable to find terminating semicolon.");
        parser.SetStringPos(sub_text_start);
        if (!(parser.ReadAsSymbol() == "."))
            break;
        CCharString sub_string = parser.ReadAsStringUntilPastString(";");
        CStringParser sub_parser(sub_string, parser.GetErrorCallback(), parser.GetFilename(), parser.GetStringPos());
        CPersistContext context(sub_parser, ErrorCallback, !comp.AreDefaultValsApplied(), PDefinitionManager, PSymbolMap, &sub_string);
        context.SetAsSingleTransfer();
        comp.Transfer(context);
        comp.SetDefaulValsApplied(true);
        context.CheckUnknownSymbols();
        CleanOutLine(text_start, text_end);
    }
    if (!found_something && !comp.AreDefaultValsApplied()) {
        CStringParser crap_parser("");
        CPersistContext crap_context(crap_parser, parser.GetErrorCallback(), true, 0, 0, 0);
        comp.Transfer(crap_context);
        comp.SetDefaulValsApplied(true);
    }
}

void CPersistContext::TransferVectorOfSubComponentsLoadText(const char* name, CPersistContext_TransferableVectorOfSubComponentsGenericType& comp)
{
    CStringParser parser(*PParser);
    long name_length = strlen(name);
    while (!Finished && parser.SkipPastWholeString(name)) {
        long text_start = parser.GetStringPos() - name_length;
        CCharString t = parser.ReadAsSymbol();
        if (t == ".") {
            t = parser.ReadAsString();
            if (t == "resize") {
                if (parser.ReadAsSymbol() == "(") {
                    long array_size;
                    CPersistTraits<long> int_traits;
                    int_traits.TransferIn(*this, parser, array_size);
                    if (parser.ReadAsSymbol() == ")") {
                        comp.Resize(array_size);
                        if (parser.ReadAsSymbol() == ";")
                            CleanOutLine(text_start, parser.GetStringPos());
                        else
                            PersistError(parser, "Unable to find terminating semicolon.");
                    }
                } else
                    PersistError(parser, "Unable to find opening bracket.");
            } else
                PersistError(parser, "Unknown command " + t);
        } else if (t == "[") {
            long array_index;
            CPersistTraits<long> int_traits;
            int_traits.TransferIn(*this, parser, array_index);
            if (array_index == comp.Size())
                comp.Resize(array_index + 1);
            if (array_index < comp.Size()) {
                if (parser.ReadAsSymbol() == "]" && parser.ReadAsSymbol() == ".") {
                    CCharString sub_string = parser.ReadAsStringUntilPastString(";");
                    CStringParser sub_parser(sub_string, parser.GetErrorCallback(), parser.GetFilename(), parser.GetStringPos());
                    CPersistContext context(sub_parser, ErrorCallback, !comp.AreDefaultValsApplied(array_index), PDefinitionManager, PSymbolMap, &sub_string);
                    context.SetAsSingleTransfer();
                    comp.Transfer(context, array_index);
                    context.CheckUnknownSymbols();
                    if (SingleTransfer)
                        Finished = true;
                    CleanOutLine(text_start, parser.GetStringPos());
                    comp.SetDefaultValsApplied(array_index, true);
                } else
                    PersistError(parser, "Unable to find terminating bracket.");
            } else
                PersistError(parser, "Out of bounds vector access");
        }
    }
}
