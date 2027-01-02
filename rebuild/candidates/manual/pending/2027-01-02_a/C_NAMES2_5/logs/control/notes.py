T='; new test on the object'; M='best-evidence:header-template-instance'; A='no PDB has STLport; '; U='thin row of 0x004977D0, plain STLport text of stlport/fable_sort.h'+T
CALLERS=[]
TH='00496ee0 00496fd0 00497060 00497130 00497160 00497200 004972e0 00497310 00497350 00497460 00497500 00497570 004975e0 00497620 00497740'.split()
MODEL={'004977d0':'unit of the sixteen functions of the CWideString sort on stlport/fable_sort.h'+T,**{a:U for a in TH}}
P='the sort of CWideString by CCaseInsensitiveStringCompare, sixteen functions from 0x00496EE0 to 0x004977D0 that one file with the plain STLport text gives in the same order; FableWin.pdb has the sort with another library in frontend_game_component.obj: '
BASIS={a:(M,A+P+w) for a,w in {'00497060':'__push_heap, called by __adjust_heap 0x00497160','00497200':'__unguarded_partition, called by __introsort_loop 0x00497740','00497350':'__make_heap, called by __partial_sort 0x00497620',
'00497500':'__linear_insert, called by __insertion_sort 0x004975E0','004975e0':'__insertion_sort, called by sort 0x004977D0','00497620':'__partial_sort, called by __introsort_loop 0x00497740','00497740':'__introsort_loop, called by sort 0x004977D0'}.items()}
HOMES={}
IDENT={'00662820':('?IsAnimCombinationAnim@CThingCreatureBase@@QBE_NJ@Z',''),'009c7ef0':('?ConvertNarratorNameToIndex@CDataBank@NGameText@@QBEJABVCCharString@@@Z','')}
MODEL.update({a:'one comment line; its old line in self_symbols.tsv is replaced by the name that the source has'+T for a in IDENT})
CAND=r'CCaseInsensitiveStringCompare|copy_backward'
B='<CWideString *,CWideString,NGameComponentHelpers::CCaseInsensitiveStringCompare>'
RELABEL={'00497060':('std','__push_heap<CWideString *,int,CWideString,NGameComponentHelpers::CCaseInsensitiveStringCompare>'),'00497160':('std','__adjust_heap<CWideString *,int,CWideString,NGameComponentHelpers::CCaseInsensitiveStringCompare>')}
