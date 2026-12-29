# 2 MB of text NEW to the repository per kit. (2026-12-26, C_PKTABLES_2) A kit of C stands in agents/C/kits already; a file whose content origin/FullDecomp has
# costs nothing a second time, so only the other files count. The limit itself and the 400 KB per file are unchanged.
kb=$(du -sk --apparent-size "$K" | cut -f1)
if [ "$kb" -gt 2048 ]; then git -C $W fetch -q origin FullDecomp; T=$(mktemp -d); git -C $W ls-tree -r FETCH_HEAD | awk '{print $3}' | sort -u > $T/b
  [ -s $T/b ] || { echo "REFUSED: could not list the repository's files"; exit 1; }
  find "$K" -type f -printf '%s %p\n' > $T/f; cut -d' ' -f2- $T/f | git -C $W hash-object --no-filters --stdin-paths > $T/h; [ "$(wc -l < $T/h)" = "$(wc -l < $T/f)" ] || { echo "REFUSED: could not read every file of the kit"; exit 1; }
  nb=$(paste -d' ' $T/h $T/f | awk 'NR==FNR{h[$1]=1;next} !($1 in h){s+=$2} END{printf "%d",(s+1023)/1024}' $T/b -); rm -r -- "$T"
  [ "$nb" -le 2048 ] || { echo "REFUSED: kit is ${kb} KB, ${nb} KB of it new to the repository"; exit 1; }; echo "kit is ${kb} KB, ${nb} KB of it new to the repository"; fi
