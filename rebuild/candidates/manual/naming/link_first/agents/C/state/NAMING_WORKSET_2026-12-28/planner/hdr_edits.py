"""hdr_edits.py: conditions of main for the merged headers (DECISIONS.md 35): (header, anchor, text put in front of the anchor). The anchor must stand exactly `n` times; else merge_hdr.py reports it.
Every `// Inline-budget:` line repeats a measurement that stands in the draft or answer named here."""
E=[
# out/drafts/00b1f200.cpp, M03.jsonl
('engine/CDecal.h','''#ifdef FABLE_RETAIL_CDECAL_SETPRIMITIVEINFO_FORCEINLINE
    FABLE_FORCEINLINE   // see SetPrimitiveInfo below
''',1,'''// Inline-budget: FABLE_FORCEINLINE (opt-in, row 0x00B1F200) -- Fable.exe expands this helper there; the default budget of that /Gr unit calls it, and a larger total
//   budget (/d2inlT1156) also expands the vector instances 0x00440F00 0x00AFE6F0 0x00AFE7C0 0x00AFE910 further than their homes.
'''),
# out/drafts/007d14b0.cpp, M02.jsonl
('engine/CDefClassBase.h','''    FABLE_FORCEINLINE CDefClassBase& operator=(const CDefClassBase& other)
''',1,'''    // Inline-budget: FABLE_FORCEINLINE -- Fable.exe expands the member copy at every element; with the implicit operator= the rows are the same, but the derived
    //   operator= in those units calls a ??4CDefClassBase of 102 bytes (0x00431F10: 77 bytes).
'''),
# b2/drafts/0060c900.cpp, 005ff190.cpp (Q06.jsonl)
('engine/CDefinitionManager.h','''namespace NUISystem { class CUIMiscThingsDef; }
#if defined(_MSC_VER)
#pragma optimize("y", off)
''',1,'''// Inline-budget: noinline (_SIZE_BODY without _EXPANDED) -- callers of the size body 0x0042B312; visible without it, row 0x0060C900 expands the lookup at
//   0x0060D069 too (9,699 for 9,635 bytes; that row stops it with inline_depth(0) at the call).
'''),
# out/drafts/004b5500.cpp (P01.jsonl, H01.jsonl)
('engine/CQuestManager.h','''// vector<CActivateQuestInfo>::_M_insert_overflow 0x004BB2E0 calls the two range helpers''',1,'''// Inline-budget: noinline on both range helpers -- without it the copy of 0x004BB2E0 in the rows 0x004B4A10 and 0x004B5500 expands them.
'''),
# out/drafts/00cd3f50.cpp (M01.jsonl)
('stlport/fable_containers.h','''#ifdef FABLE_RETAIL_STLP_VECTOR_ASSIGN_GROW_FORCEINLINE
    FABLE_FORCEINLINE
#endif
    void _M_clear() {''',1,'''// Inline-budget: FABLE_FORCEINLINE (opt-in, row 0x00CD3F50) -- the copy of vector<CWideString>::operator= 0x00433DF0 (369 bytes) expands _M_clear as Fable.exe does;
//   without the forcing switches of that row it calls its helpers (208 to 284 bytes).
'''),
# out/drafts/00afcc30.cpp (P05.jsonl)
('stlport/fable_containers.h','''template<class _Tp,class _Alloc> __declspec(noinline) void vector<_Tp,_Alloc>::_M_fill_insert(iterator position,size_type n,const _Tp& x) {''',1,'''// Inline-budget: noinline -- the row needs /d2inlT1537, which expands everything in the vector instances it emits; in Fable.exe they call each other (0x00440F00 calls
//   0x00AFE7C0). Declared only, the row's own bytes change (5,106).
'''),
# out/drafts/00531ec0.cpp (M02.jsonl)
('stlport/fable_nuisystem_list_owners.h','''#define FABLE_UI_COMPONENT_LIST_RANGE __declspec(noinline) inline
''',1,'''// Inline-budget: noinline on _M_insert_dispatch 0x0042B4C3 (row 0x00531EC0) -- called at 0x005325F6 and 0x0053268D; plain inline expands it at the first site
//   (3,722 for 3,642 bytes).
'''),
# b2/drafts/005c71aa.cpp (Q07.jsonl)
('stlport/fable_vector_long_speed.h','''template<> inline
#ifdef FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
''',1,'''// Inline-budget: noinline (existing opt-in _VECTOR_RESIZE_OUTOFLINE) on resize 0x004428F0 -- the speed copies of row 0x005C71AA hold and get this call.
'''),
# DECISIONS.md 35 c
('stlport/fable_vector_bool_grow_size.h','''#include "stlport/fable_containers.h"
''',1,'''#ifdef FABLE_STLP_VECTOR_BOOL_OVERFLOW_SIZE_H      // both define vector<bool>::_M_insert_overflow
#ifdef _MSC_VER
typedef char FableStlpVectorBoolGrowSizeNotBoth[not_together_with_fable_vector_bool_overflow_size_h];
#else
#error "stlport/fable_vector_bool_grow_size.h and stlport/fable_vector_bool_overflow_size.h define the same member: only one of them"
#endif
#endif
'''),
('stlport/fable_vector_bool_overflow_size.h','''#include "fable_compiler.h"
''',1,'''#ifdef FABLE_STLP_VECTOR_BOOL_GROW_SIZE_H          // both define vector<bool>::_M_insert_overflow
#ifdef _MSC_VER   // cl 13.10 under Wine hangs on #error and prints nothing; C2065 ends at once and prints the name
typedef char FableStlpVectorBoolOverflowSizeNotBoth[not_together_with_fable_vector_bool_grow_size_h];
#else
#error "stlport/fable_vector_bool_overflow_size.h and stlport/fable_vector_bool_grow_size.h define the same member: only one of them"
#endif
#endif
'''),
]
# instead of a line: the forced inline goes. Measured: plain `inline` gives the same own bytes and the same copies in all seven users (00550dc0 00553e60 005542f0 009cda70 00a8b990 00ae3920 00bec680)
R=[('stlport/fable_map.h','__forceinline _Rb_tree_node<CUIAliasEntry>* allocator<_Rb_tree_node<CUIAliasEntry> >::allocate(','inline _Rb_tree_node<CUIAliasEntry>* allocator<_Rb_tree_node<CUIAliasEntry> >::allocate(')]
def edit(rel,t):
    """-> (text, [what did not fit])"""
    bad=[];cr='\r\n' in t;t=t.replace('\r\n','\n')
    for r,a,n,x in E:
        if r!=rel or x in t:continue
        if t.count(a)!=n:bad.append('%d places in place of %d for the condition of main: %s'%(t.count(a),n,x.strip().split('\n')[0][:120]));continue
        t=t.replace(a,x+a)
    for r,a,x in R:
        if r!=rel:continue
        if a in t:t=t.replace(a,x)
        elif x not in t:bad.append('not found: '+a[:100])
    return (t.replace('\n','\r\n') if cr else t),bad
