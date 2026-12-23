#!/bin/bash
# selpick.sh KITFOLDER [TREE] : selection check over a WHOLE kit, before the build (program: sr/selpick.py = B6's tools/selpick.py, gate step 6b).
# Finds what a row-by-row check cannot see: a name that a kit row defines strongly at HEAD and that goes (or turns pick-any), so that landed rows OUTSIDE the kit
# run their own copy of it from then on. STOP = such a copy differs and is used: that row comes into the kit. LOOK = it differs, nothing refers to it.
# Needs in KITFOLDER, one object per kit row (<a> = row address):
#   new objects  no/<a>.obj  or  n/<a>.obj  or  g/<a>/<a>.obj ;  HEAD objects  hh/<a>.obj  or  head/<a>.obj  or  h/<a>.obj      (the layouts of vtpre.sh)
# TREE = the tree the landed rows are read from (default REPO, only read). Outside rows are compiled at HEAD one at a time in the shared
# probe slot at nice 19 (kept in KITFOLDER/selpick/w, so a second run is quick). Writes KITFOLDER/selpick/. Last line: "selpick: .. STOP, .. LOOK". Exit 1 on a STOP.
K=$(readlink -f "$1"); TREE=${2:-REPO}; [ -d "$K" ] || { echo "Use: selpick.sh KITFOLDER [TREE]"; exit 2; }
case $K in HOME/*|<S>/wt_*|<S>|<S>/sr) echo "selpick STOP: work folder $K"; exit 2;; esac
source <S>/p9_b6.env; export FABLE_ROOT=$TREE PYTHONDONTWRITEBYTECODE=1
O=$K/selpick; rm -rf "$O/n" "$O/h"; mkdir -p "$O/n" "$O/h" "$O/w"; c=0
for f in "$K"/no/*.obj "$K"/n/*.obj "$K"/g/*/*.obj; do a=$(basename "$f" .obj); [ -s "$f" ] && [[ $a =~ ^[0-9a-f]{8}$ ]] && [ ! -e "$O/n/$a.obj" ] || continue
 h=""; for x in "$K/hh/$a.obj" "$K/head/$a.obj" "$K/h/$a.obj"; do [ -s "$x" ] && { h=$x; break; }; done; [ -n "$h" ] || { echo "$a: no HEAD object"; exit 2; }
 cp "$f" "$O/n/$a.obj"; cp "$h" "$O/h/$a.obj"; c=$((c+1)); done
[ $c -gt 0 ] || { echo "selpick STOP: no objects in $K"; exit 2; }
nice -n 19 python3 -B <S>/sr/selpick.py "$TREE" "$O/n" "$O/h" "$O/w"
