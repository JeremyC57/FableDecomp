# prekitok.sh DIR : the "<-" lines of DIR/prekit.txt against DIR/prekit.ok (line 1: their number; then one line each, "HOME text"): same number and same lines, or exit 1. (main, 2026-12-27: a number alone would let another line pass)
R=$1; [ -f $R/prekit.ok ] || exit 1
seen=$(awk '/<-/{sub(/^ +/,""); gsub(/ +/," "); print h" "$0; next} {h=(length($1)==8 && $1 !~ /[^0-9a-f]/)?$1:$2}' $R/prekit.txt | sort); want=$(tail -n +2 $R/prekit.ok | sort)
[ -n "$want" ] && [ "$(grep -c '<-' $R/prekit.txt)" = "$(head -1 $R/prekit.ok)" ] && [ "$seen" = "$want" ] && { echo "$want" | sed 's/^/PREKIT accepted by list: /'; exit 0; }
echo "PREKIT the list does not fit; seen:"; echo "$seen"; exit 1
