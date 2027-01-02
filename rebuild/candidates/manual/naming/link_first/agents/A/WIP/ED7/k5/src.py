"""src.py : texts of C_NAMES2_5"""
import os
def d(s): return ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
N={'004977d0':'sort','00496ee0':'__median','00496fd0':'__unguarded_linear_insert','00497060':'__push_heap','00497130':'__unguarded_insertion_sort_aux','00497160':'__adjust_heap','00497200':'__unguarded_partition','004972e0':'__unguarded_insertion_sort',
'00497310':'__pop_heap','00497350':'__make_heap','00497460':'copy_backward','00497500':'__linear_insert','00497570':'sort_heap','004975e0':'__insertion_sort','00497620':'__partial_sort','00497740':'__introsort_loop'}
LEAF={}
for l in open(os.path.dirname(os.path.abspath(__file__))+'/leaf.tsv'): a,s=l.rstrip('\n').split('\t'); LEAF[a]=s
PAR={a:'004977d0' for a in N if a!='004977d0'}; FLAGS={a:['/Gr'] for a in N}; SAME=[]
LEAF.update({'00662820':'?IsAnimCombinationAnim@CThingCreatureBase@@QBE_NJ@Z','009c7ef0':'?ConvertNarratorNameToIndex@CDataBank@NGameText@@QBEJABVCCharString@@@Z'})
CH='include/engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h'
HED=[(CH,'''    bool operator()(const CWideString& a, const CWideString& b) const;
''','''#ifndef FABLE_RETAIL_CCASEINSENSITIVESTRINGCOMPARE_BODY
    bool operator()(const CWideString& a, const CWideString& b) const;
#else
    // Opt-in (unit 0x004977D0): the body, inline as in FableWin.pdb (game_component_helpers.hpp, lines 20-22). The file reads fable_string.h (CWideString) and <string.h> before.
    bool operator()(const CWideString& a, const CWideString& b) const { return _wcsicmp(a.GetAsCharArray(), b.GetAsCharArray()) < 0; }
#endif
''')]
NEW={'include/stlport/fable_sort.h':open(os.path.dirname(os.path.abspath(__file__))+'/new/stlport/fable_sort.h').read()}
WHAT={'00496ee0':('a, b, c, comp','the middle one of three strings',175,'returns the address of one of the three, `ret 8`'),
'00496fd0':('last, value, comp','the strings before `last` go up one place until the one before it is not greater than the value; the value goes there',106,'`ret 8`'),
'00497060':('first, hole, top, value, comp','heap: the value goes up from the hole, at most to `top`',124,'`ret 0xC`'),
'00497130':('first, last, 0, comp','each string of the range goes down to its place by 0x00496FD0; a string that is not greater must stand before the range',46,'`ret 8`'),
'00497160':('first, hole, length, value, comp','heap: the hole goes down to a leaf along the greater children, then the value goes up by 0x00497060',160,'`ret 0xC`'),
'00497200':('first, last, pivot, comp','strings less than the pivot go to the front; the start of the rest is returned',215,'returns an address, `ret 8`'),
'004972e0':('first, last, comp','the call of 0x00497130, expanded',46,'`ret 4`'),
'00497310':('first, last, result, value, comp, 0','heap: the first string goes to `result`, then the value into the heap by 0x00497160',63,'`ret 0x10`'),
'00497350':('first, last, comp, 0, 0','each parent goes down by 0x00497160, the last one first',73,'`ret 0xC`'),
'00497460':('first, last, result','copies the range, the last string first, to the place that ends at `result`; the start of the copy is returned',49,'returns an address, `ret 4`'),
'00497500':('first, last, value, comp','a value less than the first string goes to the front, any other down by 0x00496FD0',112,'`ret 8`'),
'00497570':('first, last, comp','the greatest string of the heap goes to its end, until one is left',112,'`ret 4`'),
'004975e0':('first, last, comp','each string from the second on goes to its place by 0x00497500',56,'`ret 4`'),
'00497620':('first, middle, last, 0, comp','the smallest strings of the range stand sorted in [first, middle) afterwards, by a heap',146,'`ret 0xC`'),
'00497740':('first, last, 0, depth, comp','quicksort down to parts of 16; 0x00497620 when the depth is used up',142,'`ret 0xC`')}
def texts(src):
    T={}
    T['004977d0']='''// std::sort<CWideString*, NGameComponentHelpers::CCaseInsensitiveStringCompare>(first, last, comp) -- STLport stl/_algo.c: sorts wide strings without regard to case
// Leaf: %s
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004977D0, 110 bytes, fastcall, `ret 4`. Callers: CFrontendGameComponent::GetWorldNames 0x00495890 and GetProfileNames 0x004959E0.
// Name: descriptive (no PDB has STLport). FableWin.pdb has the same sort in frontend_game_component.obj, with another library's names (_Sort, _Push_heap ..) and with this comparator,
//   which stands in game_component_helpers.hpp, lines 20-22.
// Unit: the whole sort. VC7.1 writes it in the order in which it stands in Fable.exe, 0x00496EE0 to 0x004977D0. Thin rows of this file:
//   0x00496EE0 __median, 0x00496FD0 __unguarded_linear_insert, 0x00497060 __push_heap, 0x00497130 __unguarded_insertion_sort_aux, 0x00497160 __adjust_heap, 0x00497200 __unguarded_partition,
//   0x004972E0 __unguarded_insertion_sort, 0x00497310 __pop_heap, 0x00497350 __make_heap, 0x00497460 copy_backward, 0x00497500 __linear_insert, 0x00497570 sort_heap, 0x004975E0 __insertion_sort,
//   0x00497620 __partial_sort, 0x00497740 __introsort_loop.
// The object also holds eight functions of the sort that stand in Fable.exe without a caller and have no row: swap 0x00496F90, iter_swap 0x004970F0, __copy_backward_ptrs 0x004973A0,
//   __pop_heap_aux 0x004973E0, make_heap 0x00497440, pop_heap 0x004974A0, __final_insertion_sort 0x004976C0, partial_sort 0x00497700.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCASEINSENSITIVESTRINGCOMPARE_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_sort.h"
#include "engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h"

typedef NGameComponentHelpers::CCaseInsensitiveStringCompare TCompare;
template void FABLE_FASTCALL std::sort(CWideString*, CWideString*, TCompare);
'''%LEAF['004977d0']
    for a,(args,what,n,end) in WHAT.items():
        T[a]='''// std::%s(%s) of the CWideString sort 0x004977D0 -- %s
// Leaf: %s
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, fastcall, %s.
// Name: %s
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x004977D0; it has no code of its own.
#include "../src/compiled/%s"
'''%(N[a],args,what,LEAF[a],a.upper(),n,end,'FableWin.pdb, frontend_game_component.obj.' if a=='00497570' else 'descriptive (no PDB has STLport); template types as in the unit.',src('004977d0'))
    R=os.environ['W'].rstrip('/')+'/rebuild/src/compiled/'   # one comment line each; the code stays
    for a,x in (('00662820','Was ?IsAnimCombinationAnim@CThingCreatureBase_Methods@@QAE_NJ@Z.'),('009c7ef0','(was ?ConvertNarratorNameToIndex@CDataBank@@QBEJABVCCharString@@@Z)')):
        t=open(R+src(a),newline='').read(); assert t.count(x)==1,a; e=x[:-1] if x[-1]=='.' else x; T[a]=t.replace(x,e+', in self_symbols.tsv until C_NAMES2_5'+('.' if x[-1]=='.' else ''))
    return T
