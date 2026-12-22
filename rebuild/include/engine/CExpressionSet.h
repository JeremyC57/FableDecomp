#ifndef FABLE_ENGINE_CEXPRESSIONSET_H
#define FABLE_ENGINE_CEXPRESSIONSET_H
#include "rebuild_abi.h"
#include "engine/CVectorMap.h"
// Original enum values independently recovered from Ego_r and FableWin raw TPI.
enum EExpressionType {
    EXPRESSION_NULL = 0,
    EXPRESSION_DEFAULT = 1,
    EXPRESSION_FEAR = 2,
    EXPRESSION_HAPPY = 3,
    EXPRESSION_CONFUSED = 4,
    EXPRESSION_FURTIVE = 5,
    EXPRESSION_SERIOUS = 6,
    EXPRESSION_SQUINT = 7,
    EXPRESSION_EVIL = 8,
    EXPRESSION_CONTENT = 9
};
class CMemoryDataInputStream;
class CDataOutputStream;
class CExpressionSet {
public:
    class CEntry {
    public:
        EExpressionType Type;
        long AnimIndex;
    };
    void TransferBinaryIn(CMemoryDataInputStream&);
    void TransferBinaryOut(CDataOutputStream&) const;
#ifdef FABLE_RETAIL_CEXPRESSIONSET_ADD_GETRANDOMEXPRESSION
    // Opt-in (rows 0x0086F510 / 0x0086F600 and the callers 0x00729410 / 0x007294A0): the PDB members ?Add@CExpressionSet@@QAEXABVCEntry@1@@Z
    // and ?GetRandomExpression@CExpressionSet@@QBEJW4EExpressionType@@AAK@Z, next to TransferBinaryIn / TransferBinaryOut in Ego_r and retail.
    void Add(const CEntry&);                                              // 0x0086F600
    long GetRandomExpression(EExpressionType, unsigned long& seed) const;  // 0x0086F510
#endif
#ifdef FABLE_RETAIL_CPERSIST_ORIGINAL_CLASS_TYPES_PASS22
    // Both full PDB classes prove the original alias and protected field. LF_NESTTYPE does not separately encode alias access.
    typedef CVectorMap<EExpressionType,CEntry> TExpressionMap;
protected:
    TExpressionMap Expressions;
#else
private:
    CVectorMap<EExpressionType,CEntry> Expressions;
#endif
};
FABLE_STATIC_ASSERT_AT(32, sizeof(CExpressionSet)==0x10);
#endif
