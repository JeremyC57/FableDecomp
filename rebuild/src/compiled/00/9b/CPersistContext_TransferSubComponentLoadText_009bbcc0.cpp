// CPersistContext::TransferSubComponentLoadText(const char* name, CPersistContext_TransferableSubComponentGenericType& comp) -- find each `<name>.<...>;` command in the text being loaded, transfer the subcomponent from a single-transfer sub-context over the command's text and blank the command out of the string being cleaned; when no command names it and its defaults were never applied, transfer it once from an empty parser with defaults on
// Leaf: ?TransferSubComponentLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableSubComponentGenericType@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BBCC0, length 1106 bytes, ret 8. Identity: FableWin.pdb 0x02FEC010 (same mangled name, protected).
// Callees: CStringParser(const CStringParser&) 0x0046381B, SkipPastWholeString 0x009B9C00, SkipPastString 0x009B9BA0, SetStringPos
//   0x009B9940, ReadAsSymbol 0x009BA790, ReadAsStringUntilPastString 0x009BA3E0, CStringParser(const char*, ...) 0x00414E30,
//   Init(const char*, ...) 0x009B9530 (from the inline CStringParser(const CCharString&, ...) body), CPersistContext::PersistError
//   0x009BAA90, CheckUnknownSymbols 0x009BBBF0, CBasicString<char>::operator==(const char*) 0x004115A0, CCharString 0x0099EBF0 /
//   0x0099EAE0 / 0x0099E4B0 / 0x0099EFB0, CBaseClass 0x0099A2D0 / 0x0099A2E0, _List_base dtor 0x004046B0, operator new/delete;
//   the subcomponent's virtual slots Transfer +0, AreDefaultValsApplied +4, SetDefaulValsApplied +8.
// Shape: FableWin's statement order. The non-'.' exit is `break` (FableWin 0x02FEC385 jumps to the after-loop test 0x02FEC4C9 after
//   an assert that release builds drop); with `return` VC7.1 weights the frame differently (parser below the context, 1140v1106).
//   The default ?: GetAsCharArray (no _SELECT opt-in) gives retail's inline-ctor select and CleanOutLine's [eax+ecx].
// Same-TU body (R3, for the coordinator): CPersistContext(CStringParser&, ...) 0x009BADD0 and CleanOutLine 0x009BB0D0 are defined
//   here as strong bodies (EQ with retail; the landed sibling 0x009BC120 precedent), so VC7.1 expands them in place.
// Pick-any: every bound copy EQ (pickany_vs_retail.py); ??1?$list@VCStringParserCommentBoundaries..@@QAE@XZ reads NEQ against its folded
//   binding 0x004046B0 but is retail's 5-byte `jmp` thunk at 0x00404710 (EQ there).
// Names: the subcomponent interface (no shared header; Ego_r TPI class, size 4) uses the PDB spellings of its template overrides
//   (FableWin ?Transfer@?$CPersistContext_TransferableSubComponent@..@@EAEXAAVCPersistContext@@@Z, ?AreDefaultValsApplied@..@@EAE_NXZ,
//   ?SetDefaulValsApplied@..@@EAEX_N@Z, the PDB's own spelling).
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_CTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#include <string.h>
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
class CPersistContext_TransferableSubComponentGenericType {
public:
    virtual void Transfer(CPersistContext&)=0;
    virtual bool AreDefaultValsApplied()=0;
    virtual void SetDefaulValsApplied(bool)=0;
};
inline CPersistContext::CPersistContext(CStringParser& parser,void (__fastcall *error_handler)(const CCharString&),bool use_defaults,const CDefinitionManager* pdef_manager,const CSymbolMap* psymbols,CCharString* pstring_to_clear)
{
    Mode=MODE_LOAD_TEXT;
    PDefinitionManager=pdef_manager;
    PSymbolMap=psymbols;
    PParser=&parser;
    ErrorCallback=error_handler;
    PStringToClean=pstring_to_clear;
    UseDefaults=use_defaults;
    UseCRCCheck=false;
    Finished=false;
    SingleTransfer=false;
}
void CPersistContext::CleanOutLine(long start,long end)
{
    if(PStringToClean){
        char* text=(char*)PStringToClean->GetAsCharArray();
        for(long i=start;i<end;++i)if(text[i]!='\n')text[i]=' ';
    }
}
void CPersistContext::TransferSubComponentLoadText(const char* name,CPersistContext_TransferableSubComponentGenericType& comp)
{
    bool found_something=false;
    long name_length=strlen(name);
    CStringParser parser(*PParser);
    while(!Finished&&parser.SkipPastWholeString(name)) {
        found_something=true;
        long sub_text_start=parser.GetStringPos();
        long text_start=parser.GetStringPos()-name_length;
        long text_end=text_start;
        if(parser.SkipPastString(";"))text_end=parser.GetStringPos();
        else PersistError(parser,"Unable to find terminating semicolon.");
        parser.SetStringPos(sub_text_start);
        if(!(parser.ReadAsSymbol()=="."))break;
        CCharString sub_string=parser.ReadAsStringUntilPastString(";");
        CStringParser sub_parser(sub_string,parser.GetErrorCallback(),parser.GetFilename(),parser.GetStringPos());
        CPersistContext context(sub_parser,ErrorCallback,!comp.AreDefaultValsApplied(),PDefinitionManager,PSymbolMap,&sub_string);
        context.SetAsSingleTransfer();
        comp.Transfer(context);
        comp.SetDefaulValsApplied(true);
        context.CheckUnknownSymbols();
        CleanOutLine(text_start,text_end);
    }
    if(!found_something&&!comp.AreDefaultValsApplied()) {
        CStringParser crap_parser("");
        CPersistContext crap_context(crap_parser,parser.GetErrorCallback(),true,0,0,0);
        comp.Transfer(crap_context);
        comp.SetDefaulValsApplied(true);
    }
}