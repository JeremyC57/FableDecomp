exec(open('/opt/fable_lane/p9_b6/tools/fixcommon.py').read())
O=[]
oracle(O); catalog([])
findings2(['00d00050','00d8fa30','00ea0b10'],{}); diffcopy('k55')
logs('k55/DEFINERS.tsv')
# the three deleting destructors had no line in self_symbols.tsv, so the copies in the six units had no address to be compared with
have=rd('SELF_SYMBOLS.tsv')
wr('SELF_SYMBOLS.tsv',have.rstrip('\n')+'\n'+''.join('%s\t%s\tRELOCATION_MATCH\t%s\n'%(a,s,s) for a,s in (('00daabd0','??_GCQ_MinionClifftopChaseScript@NScript@@UAEPAXI@Z'),('00e5d110','??_GCV_BeggarAndChildScript@NScript@@UAEPAXI@Z'),('00e9fba0','??_GCV_IntroductionToTrophiesScript@NScript@@UAEPAXI@Z')) if a not in have))
