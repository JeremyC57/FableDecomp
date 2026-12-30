# prebq.sh KIT BASE: the pre-check alone, under build.lock, at the base the kit was built on
S=SCRATCH; L=$S/lanes/CD2; exec 7>$S/lanes/build.lock; flock 7; [ $(df -m / | awk 'END{print $4}') -ge 6000 ] || { echo "STOP disk"; exit 1; }
BASEREF=$2 bash $L/tools/preb.sh $1 > $L/$1.pb.log 2>&1; date -u; grep -v "^$" $L/$1.pb.log | tail -30 | cut -c1-300
