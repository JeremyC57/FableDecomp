# stops the snapshot build: no new batch, running cl runs end, their complete objects move to obj
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/LK2/chainenv.sh
for p in $(pgrep -f "bash $L/(snapn|snap10|snap|part|part2).sh"); do kill $p; done
P=$(pgrep -f "^python3 $T/probe/build_objs.py"); kill -STOP $P
for i in $(seq 90); do pgrep -f 'cl\.exe @Z:.*LK2.lp1.src' > /dev/null || break; sleep 1; done
pgrep -f 'cl\.exe @Z:.*LK2.lp1.src' > /dev/null && { kill -CONT $P; echo "cl still runs, build goes on"; exit 1; }
python3 - $L/lp1 $G <<'X'
import sys,os,glob,struct
n=0
for p in glob.glob(sys.argv[1]+"/src/*/*.obj"):
    b=open(p,"rb").read()
    try:
        sp,ns=struct.unpack_from("<II",b,8); e=sp+18*ns
        assert sp and e+struct.unpack_from("<I",b,e)[0]==len(b)
    except Exception: print("incomplete",p); continue
    os.replace(p,sys.argv[1]+"/obj/"+os.path.basename(p)); n+=1
print("moved",n)
X
kill -9 $P; sleep 1; rm -rf "$L/lp1/src"; ls $L/lp1/obj | wc -l
