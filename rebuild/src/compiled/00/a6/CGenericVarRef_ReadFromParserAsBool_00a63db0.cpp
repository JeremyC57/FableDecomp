// CGenericVarRef::ReadFromParserAsBool
// Leaf: ?ReadFromParserAsBool@CGenericVarRef@@AAE_NAAVCStringParser@@@Z
#include "fable_compiler.h"
#include "fable_string.h"
#define CStringParser CStringParserDonor
#include "engine/CStringParser.h"
#undef CStringParser
// Native parser is0x28 vs donor0x30 due to the native list. Only the true thiscall member is used.
class CParsedItem;
class CStringParser { public:CStringParser();void*VTable;unsigned char NativeState[0x24];bool ReadNextItem(CParsedItem&);}; // ctor PDB00492230, ReadNextItem009BA080/PDB00B0EB60
class CParsedItem {public:CParsedItem(){} long Type;long Value;CCharString String;const CCharString& GetString()const;}; // real ctor PDB01911740 constructs only String; GetString009B9880/PDB00B0E410
// Fix (sweep 3): the callee 0x009B9880 is CParsedItem::GetString, not GetSymbol (0x009B9870): retail's run 0x009B9870..0x009B98A0
// follows the PDB member order GetSymbol, GetString, GetInteger, GetFloat, and this reads a type-2 item (InitAsString's type).
extern char EmptyString[]; //0129AAF4
FABLE_FORCEINLINE CCharString::operator const char*()const{return !storage_?EmptyString:storage_->text;}
extern "C" int __cdecl _stricmp(const char*,const char*); // MSVCR71.dll IAT014400EC via00BFEBA8
FABLE_FORCEINLINE bool operator==(const CCharString&a,const CCharString&b){return _stricmp(a,b)==0;}
class CGenericVar { public:CGenericVar();long Padding;long Type;CCharString ValString;long ValSLONG;unsigned long ValULONG;bool ValBool;float ValFloat;bool ReadFromParserAsBool(CStringParser&);}; // actual ctor PDB030A8B30; bool+14h
struct CGenericVarRef {CGenericVarRef(bool&);long Type;union{bool*ValBool;void*Value;};private:bool ReadFromParserAsBool(CStringParser&);bool ReadFromParserAsSLONG(CStringParser&);bool ReadFromParserAsFloat(CStringParser&);bool ReadFromParserAsString(CStringParser&);public:bool ReadFromParser(CStringParser&);}; // actual bool-ref ctor PDB018A3D80

bool CGenericVarRef::ReadFromParserAsBool(CStringParser& parser){
 CParsedItem item;
 if(parser.ReadNextItem(item)&&item.Type==2){
 bool same;{CCharString text("TRUE",-1);same=item.GetString()==text;}
 if(same){*ValBool=true;return true;}
 {CCharString text("FALSE",-1);same=item.GetString()==text;}
 if(same){*ValBool=false;return true;}
 }return false;
}