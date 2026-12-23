#!/bin/bash
# tidy.sh KIT : edits.patch into logs, scratch paths out of the logs, _work to $L/work_KIT; then ship.sh dry
k=$1; cp $L/kit_$k/edits.patch $KITS/$k/logs/; grep -rlF "$S" $KITS/$k/logs $KITS/$k/*.tsv $KITS/$k/*.txt $KITS/$k/README.md 2>/dev/null | while read -r f; do sed -i "s|$S|\$S|g" "$f"; done
[ -d "$KITS/$k/_work" ] && { rm -rf "${L:?}/work_${k:?}"; mv "$KITS/$k/_work" "$L/work_$k"; }
S=$S timeout 280 bash $S/ship.sh $k rebuild/candidates/manual/pending/$k $k "$2" dry; echo "ship dry rc $?"
