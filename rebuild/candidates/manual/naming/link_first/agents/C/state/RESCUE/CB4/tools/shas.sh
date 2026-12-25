# shas.sh KIT: per-file sha list of the kit -> $L/KIT.shas.txt
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/ht.sh; K=$1; (cd $KITS/$K/stage; find . -type f | sort | xargs sha1sum; cd ..; sha1sum README.md *.tsv) > $L/$K.shas.txt; wc -l $L/$K.shas.txt; (cd $KITS/$K/stage; find . -type f | sort | xargs sha1sum | sha1sum | cut -c1-10)
