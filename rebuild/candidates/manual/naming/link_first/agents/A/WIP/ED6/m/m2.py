"""m2.py : tree, set, symbol map rows of 06A on the shared headers -> w/lm"""
exec(open(__import__('os').environ['S']+'/keep/ED6/m/m1.py').read().split('VEC=')[0])
def head(a,mark): t=rd(a); return t[:t.index(mark)]
T='''#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_RELATIONAL_PASS32   // CWideString::operator< 0x0099AF70
#define FABLE_RETAIL_STLP_MAP
%s#include "fable_string.h"
#include "stlport/fable_map.h"

typedef std::pair<const CWideString, bool> CSignature;
typedef std::_Rb_tree<CWideString, CSignature, std::_Select1st<CSignature>, std::less<CWideString>, std::allocator<CSignature> > CSignatureTree;
%s
'''
Y='#pragma optimize("y", off)\n'
wr('00485a46',head('00485a46','#pragma optimize')+T%('','template std::_Rb_tree_node<CSignature>* CSignatureTree::_M_create_node(const CSignature&);'))
wr('00485bf0',head('00485bf0','#include "fable_compiler.h"')+T%('#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY\n',Y+'template CSignatureTree::iterator CSignatureTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const CSignature&, std::_Rb_tree_node_base*);\n#pragma optimize("y", on)'))
wr('00485e5c',head('00485e5c','#include "fable_compiler.h"')+T%('',Y+'template std::pair<CSignatureTree::iterator, bool> CSignatureTree::insert_unique(const CSignature&);\n#pragma optimize("y", on)'))
for a,s in (('006b9530','SetAsEnemyOfFaction'),('006b94e0','SetAsAlliedWithFaction')):
    t=rd(a); wr(a,head(a,'class CCharString {')+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_CFACTION_SCRIPTRELATIONS
#include "engine/CFaction.h"

'''+t[t.index('void CFaction::'+s):])
for a in ('009e5420','009e54e0'):
    t=rd(a); b=t[t.index('void CSymbolMap::AddSymbolDirty'):]
    wr(a,head(a,'#include "fable_compiler.h"')+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_ADD
#define FABLE_RETAIL_CVECTORMAP_ADD_FORCEINLINE   // Add is expanded here (home 0x009E7C00)
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSYMBOLMAP_NAMESUSED
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#define FABLE_RETAIL_CSYMBOLMAP_SYMBOLINFO_CTOR
#include "engine/CSymbolMap.h"

'''+('extern CCharString GNullName;         // 0x013CAA30 ("NULL")\n\n' if a=='009e5420' else '')+b.replace('insert_unique','insert'))
