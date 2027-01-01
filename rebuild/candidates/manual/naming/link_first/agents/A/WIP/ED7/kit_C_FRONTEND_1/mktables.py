import os
K=os.environ['L']+'/kit_C_FRONTEND_1/'; W=os.environ['W']+'/'
V='AAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z'; C='@CFrontendGameComponent@@'
open(K+'C_FRONTEND_1.tsv','w').write(open(os.environ['L']+'/kit_C_STRONG_2D/C_STRONG_2D.tsv').read().split('\n')[0]+'\n')
H=[('004963a0','?GetSaveNames'+C+'CIX'+V,'?GetSaveNames'+C+'SIX'+V,'00495830'),('004963a0','?GetProfileNames'+C+'CIX'+V,'?GetProfileNames'+C+'SIX'+V,'004959e0'),('004944c0','?ClearString'+C+'AAEXXZ','?ClearString'+C+'AAEXXZ','004944c0')]
open(K+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in H))
T='becomes a thin row of the unit 0x004963A0; new comment head; new test on the unit\'s object'
open(K+'MODEL.tsv','w').write('row\tedit\n004963a0\tthe unit: class from engine/CFrontendGameComponent.h, GetSaveNames and GetProfileNames public, event types by name; new test\n'+''.join('%s\t%s\n'%(a,T) for a in '00494520 00494680 00494770 004944c0 00495fe0'.split()))
X="CThing*,`anonymous namespace'::CThingCompare_InDirectionOfAndNearestToHeuristicBitch>"
LAB={'00978a00':('std','__push_heap<CThing**,int,'+X,'the landed row: std::__push_heap over CThing** with the comparator of 0x00978790, compared equal; was the label of the float heap'),
 '009789b0':('std','__unguarded_linear_insert<CThing**,'+X,'the landed row: std::__unguarded_linear_insert over CThing** with the comparator of 0x00978790, compared equal'),
 '0097ada0':('std','__unguarded_linear_insert<CThing**,'+X,'the landed row: std::__unguarded_linear_insert over CThing** with the comparator of 0x0097ABF0, compared equal')}
rd=lambda p:{l.split('\t')[0]:l.split('\t') for l in open(W+p,encoding='utf-8',errors='replace').read().split('\n') if l}
man=rd('rebuild/manifest/functions.tsv'); can=rd('rebuild/oracles/auto-re-candidates.tsv')
def put(f,h,L): open(K+'extra/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in L))
put('LABELS.tsv','address\tname\tevidence',[(a,m+'::'+f,e) for a,(m,f,e) in sorted(LAB.items())])
put('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',[(a,m,f,man[a][1],man[a][2]) for a,(m,f,e) in sorted(LAB.items())])
put('ORACLE_EDITS.tsv','address\tfield\told\tnew',[(a,'name',can[a][1],m+'::'+f) for a,(m,f,e) in sorted(LAB.items())])
