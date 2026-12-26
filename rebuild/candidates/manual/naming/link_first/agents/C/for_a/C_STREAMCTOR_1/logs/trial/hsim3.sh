# hsim.sh : conditions a) to e) of harmless_copy.py for the 34 rows as they will read once the line stands: the module's reader of slot_copy.tsv is replaced in this process only, no file is written
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=C_STREAMCTOR_1; R=$L/r/$K; D=$S/codex_review/kits/$K; . $L/e.sh; W=$S/wt_cb2_h; export W FABLE_ROOT=$W FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" R D; cd $W; cp -r $D/stage/. $W/
python3 -B - > $R/hsim3.out 2>&1 <<'P'
import os,sys
W,R,D=os.environ['W'],os.environ['R'],os.environ['D']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit')
import harmless_copy as H
Y='??_GCMemoryDataInputStream@@UAEPAXI@Z'; o=H.Obj(R+'/e/00993b50.obj'); h=H.copy_hash(o,o.find(Y)[0])
O=H.Order(W); T=[a for a in open(R+'/in.txt').read().split() if a!='00993b50']; print('own lines',sum(a in O.pos for a in T)); [O.pos.pop(a,None) for a in T]
H.slot_list=lambda root:[['0123675c','0','00485420',Y,'00993b50',h]]
for a in open(R+'/in.txt').read().split():
    print(a,H.check(D,a,'00485420',Y,R+'/hc/%s.obj'%a,open(R+'/hc/%s.pk'%a).read(),R+'/hc/home.obj',W,O) or 'every condition holds')
P
git checkout -q -- rebuild; echo HSIM_DONE >> $R/hsim3.out
