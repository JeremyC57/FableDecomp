#ifndef FABLE_ENGINE_CGENERICVAR_H
#define FABLE_ENGINE_CGENERICVAR_H
#ifdef FABLE_RETAIL_CGENERICVAR_PASS27
#include "fable_string.h"
enum EGenericVarType {
    GENERIC_VAR_NULL, GENERIC_VAR_SLONG, GENERIC_VAR_ULONG, GENERIC_VAR_FLOAT,
    GENERIC_VAR_BOOL, GENERIC_VAR_STRING, GENERIC_VAR_GENERIC_VAR
};
class CGenericVar {
public:
#ifdef FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#ifdef FABLE_RETAIL_CGENERICVAR_DEFAULT_CTOR
    // Opt-in (rows 0x009EA150, 0x009EA6C0): two members of Ego_r.pdb's and FableWin.pdb's class. InitAsType is inline in 0x009EA6C0 and has no address of its own.
    CGenericVar();                                                       // 0x009EA150 ??0CGenericVar@@QAE@XZ
    void InitAsType(EGenericVarType type) { Type = type; }
#endif
    virtual ~CGenericVar() {}
    virtual void Init(const float&);
    virtual void Init(const long&);
    virtual void Init(const unsigned long&);
    virtual void Init(const bool&);
    virtual void Init(const CCharString&);
    bool ReadFromParser(class CStringParser&);
#else
    virtual ~CGenericVar();
#endif
#if defined(FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS) && !defined(FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29)
    bool ReadFromParser(class CStringParser& parser);                      // 0x00A64360, all three PDBs (public)
#endif
    float GetFloat() const { return ValFloat; }
#ifdef FABLE_RETAIL_CGENERICVAR_GETULONG
    // Opt-in (agent DEF, 2026-12-06, rows 0x009EAA50 / 0x009EAA80 / 0x009EAAB0 / 0x009EAB10, the CConsole colour commands): the public accessor
    // ?GetULONG@CGenericVar@@QBEKXZ (Ego_r.pdb + FableWin.pdb). Inline: the commands read each argument's ValULONG (+0x10) straight from the
    // vector element (`mov ebx,[eax+2Ch]`, 0x009EAA56). No layout change.
    unsigned long GetULONG() const { return ValULONG; }
#endif
#ifdef FABLE_RETAIL_CGENERICVAR_GETSTRING
    // Opt-in (agent DEF, 2026-12-06, row 0x009ECD40 CConsole::ConsoleRunStringBinding): the public accessor ?GetString@CGenericVar@@QBE?AVCCharString@@XZ
    // (Ego_r.pdb 0x00410020 + FableWin.pdb 0x018BFF80), by value. Inline in that row: the result is copy-constructed from ValString (+8)
    // straight into the caller's local (`add eax,8 ; push eax ; lea ecx,[local] ; call CCharString::CCharString(const CCharString&) 0x0099EC30`).
    // No layout change.
    CCharString GetString() const { return ValString; }
#endif
#ifdef FABLE_RETAIL_CGENERICVAR_GET_CHARSTRING
    // Opt-in (agent DEF, 2026-12-06, row 0x00419CE0 NGlobalConsole::ConsoleActivateQuest): FableWin.pdb 0x018BED60
    // ?Get@CGenericVar@@QBEXAAVCCharString@@@Z (one PDB; inline in Ego_r.pdb and in retail): the caller's string is assigned from ValString
    // (+8) in place (`add ecx,8 ; push ecx ; lea ecx,[local] ; call CCharString::operator= 0x0099EFB0`, 0x00419CFC). No layout change.
    void Get(CCharString& value) const { value = ValString; }
#endif
#ifdef FABLE_RETAIL_CGENERICVAR_GETBOOL
    // Add-only opt-in (missing-code kit MC1_GCONSOLE_1, row 0x00413880 GConsoleEnableCodeSectionLoading): FableWin.pdb ?GetBool@CGenericVar@@QBE_NXZ
    // (one PDB; inline in Ego_r.pdb and in retail): the row reads ValBool (+0x14) of the vector element in place (`mov cl,[eax+14h]`,
    // 0x00413883). No layout change.
    bool GetBool() const { return ValBool; }
#endif
#ifdef FABLE_RETAIL_CGENERICVAR_GETSLONG_ONE
    // ?GetSLONG@CGenericVar@@QBEJXZ (Ego_r.pdb, FableWin.pdb); expanded in retail: row 0x0051FA00 reads ValSLONG (+0x0C) in place.
    long GetSLONG() const { return ValSLONG; }
#endif
protected:
#ifdef FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS
    // Opt-in (rows 0x00A64230, 0x00A64360): the five protected readers, one per type, as all three PDBs have them. ReadFromParserAsString is
    // expanded in 0x00A64360; its own copy 0x00A64190 has no row yet. It needs FABLE_RETAIL_CSTRINGPARSER_READQUOTED. All are declarations only.
    bool ReadFromParserAsFloat(class CStringParser& parser);               // 0x00A641A0
    bool ReadFromParserAsBool(class CStringParser& parser);                // 0x00A64230
    bool ReadFromParserAsSLONG(class CStringParser& parser);               // 0x00A640D0
    bool ReadFromParserAsULONG(class CStringParser& parser);               // 0x00A64130
    bool ReadFromParserAsString(class CStringParser& parser);
#endif
    EGenericVarType Type;
    CCharString ValString;
    long ValSLONG;
    unsigned long ValULONG;
    bool ValBool;
    float ValFloat;
};
#endif
#endif
