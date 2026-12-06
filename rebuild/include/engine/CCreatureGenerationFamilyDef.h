#ifndef FABLE_ENGINE_CCREATUREGENERATIONFAMILYDEF_H
#define FABLE_ENGINE_CCREATUREGENERATIONFAMILYDEF_H
// New header (chunk 2017, row 0x00974110 CAIStateGroup_JackOfBladesBase::Summon). RTTI .?AVCCreatureGenerationFamilyDef@@ :
// CParentDefClassBase (ghidra_out/rtti_bases.tsv). Members: Ego_r.pdb TPI names and order (Creatures vector<long>, DifficultyLevel,
// GeneratorObject, GenerationTypes vector<ECreatureGeneratorGenerateType>), at the retail offsets: CParentDefClassBase is 0x39 bytes
// (packed), so Creatures sits at +0x3C (Summon reads its start / finish at +0x3C / +0x40, 0x009741BB) where Ego_r has +0x40.
// Needs FABLE_RETAIL_DEF_CLASS_BASE (engine/CParentDefClassBase.h).
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_GENERATOR_CREATE_PASS29
enum ECreatureGeneratorGenerateType { GENERATE_NORMAL,GENERATE_AMBUSH_DROP_IN,GENERATE_AMBUSH_JUMP_OUT,GENERATE_GENERATOR_ANIMATION,GENERATE_UNDEAD };
#else
enum ECreatureGeneratorGenerateType;                                     // MS forward enum
#endif
class CCreatureGenerationFamilyDef : public CParentDefClassBase {
public:
#ifdef FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_TRANSFER
// Opt-in (NF40, 2026-11-16, row 0x004696C1 CCreatureGenerationFamilyDef::Transfer): Ego_r.pdb / FableWin.pdb ?Transfer@CCreatureGenerationFamilyDef@@UAEXAAVCPersistContext@@@Z,
// the def's override of CDefClassBase::Transfer (virtual slot 18). Declaration only (the elaborated class needs no include); no layout change.
public: virtual void Transfer(class CPersistContext&);
public:
#endif
    std::vector<long> Creatures;                                         // +0x3c
    long DifficultyLevel;                                                // +0x48
    long GeneratorObject;                                                // +0x4c
    std::vector<ECreatureGeneratorGenerateType> GenerationTypes;         // +0x50
#ifdef FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CCreatureGenerationFamilyDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ASSIGN_DECL
// Opt-in (wfh2 WH2E, 2026-12-01, item F571-6, row 0x0045C614 CCreatureGenerationFamilyDef::operator=): Ego_r.pdb / FableWin.pdb
// ??4CCreatureGenerationFamilyDef@@QAEAAV0@ABV0@@Z, the out-of-line copy assignment (retail 0x0045C614; slot 19 Copy 0x0045C60F jumps to it).
// Declaration only; no layout change. Its member assignments are calls only with FABLE_RETAIL_STLP_VECTOR_ASSIGN (retail: vector<long>
// 0x00454886, vector<ECreatureGeneratorGenerateType> 0x0045C64D).
public: CCreatureGenerationFamilyDef& operator=(const CCreatureGenerationFamilyDef& other);
#endif
#ifdef FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045C769 CCreatureGenerationFamilyDef::Alloc): declarations only, no layout change.
    // ??0CCreatureGenerationFamilyDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00455FCA; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CCreatureGenerationFamilyDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Copy@CCreatureGenerationFamilyDef@@UAEXPBVCDefClassBase@@@Z 0x0045C60F (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CCreatureGenerationFamilyDef@@UAEKXZ 0x00455FF0 (Ego_r.pdb + FableWin.pdb)
public:
    CCreatureGenerationFamilyDef();
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
