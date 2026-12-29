import sys,os,pickle
sys.path.insert(0,'@S@/lanes/ahead/t/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
A='@S@/lanes/ahead/'; P,m=CP.pairs(A+'t','@S@/census/cache'); pickle.dump((P,m),open(A+'P.pkl','wb')); print(len(P),'miss',len(m),m[:20])
