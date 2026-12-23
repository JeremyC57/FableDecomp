import sys
sp, c = sys.argv[1:3]
m = {'??$__copy_backward@': ['FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD', 'FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL'],
     '??$fill@': ['FABLE_RETAIL_STLP_FILL_FASTCALL'], '??$__copy_backward_ptrs@': ['FABLE_RETAIL_THEME_FILL_HELPERS_PASS30'],
     '??$__uninitialized_fill_n@': ['FABLE_RETAIL_GROUP_REMAP_PASS29'], '??$uninitialized_fill_n@': ['FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE'],
     '??$__uninitialized_copy@': ['FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26'], '??$__destroy_aux@': ['FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL']}
d = [x for k, v in m.items() if sp.startswith(k) for x in v]
t = open(c).read().replace(' __fastcall ', ' FABLE_FASTCALL ')
open(c, 'w').write(''.join('#define %s\n' % x for x in d) + '#include "rebuild_abi.h"\n' + t)
