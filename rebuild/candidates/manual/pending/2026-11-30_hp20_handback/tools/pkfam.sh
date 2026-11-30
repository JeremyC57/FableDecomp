#!/usr/bin/env bash
# pkfam.sh <pk.tsv>...: the drawer destructor-family lines (??1 / ??_G / DeleteData of the 11 drawers + StatUpdates) of pk_all TSVs.
for f in "$@"; do echo "== $(basename $f)"; awk -F'\t' '$10 ~ /^(\?\?1|\?\?_G|\?DeleteData@\?\$CCountedPointer@V)CDraw(2DText|AbilityButtons|GuildSeal|Health|MeleeActionButtonEffects|MiniMap|Perceivers|QuestInfo|QuickAccessIcons|SpiritTargetingCursor|Stamina|StatUpdates)@NPlayerGui/ {s=$10; sub(/@NPlayerGui@@.*/,"",s); print $1,$2,$3,$4,$5,$6,$7,"leafref="$8,"reach="$9,s}' $f; done
