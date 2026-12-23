import csv,os,sys,collections as C,re,struct,pickle
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
W=S+'/wt_gen';GEN=W+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen'
O=S+'/lanes/LK2/out4/';LP=S+'/lanes/LK2/lp4/';ME=S+'/research/RS3/'
EXE=S+'/dl/game/Fable The Lost Chapters/Fable.exe'
sys.path.insert(0,GEN);sys.dont_write_bytecode=True
import lkcommon as L, rtti
def R(p):
    return list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
def objpath(a): return LP+'obj/'+a+'.obj'
