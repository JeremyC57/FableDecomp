#!/usr/bin/env bash
# g569.sh <batch>: NF569 per-row gates on runpair481's objects (work/wd_<b>h, work/wd_<b>n), no compile except name_gate:
#   objcmp (leaf section bytes + relocation offsets HEAD v new), .drectve, defined-symbol sets (??_7/??_G/??_E/??_R), Leaf defined,
#   undefined-symbol diff, callee pairs (nf.py xr, differential + absolute), pk_all --leaf --tsv --merge-anon --fold-eg (HEAD + new),
#   name_gate HEAD v new (S=work/fakeS, FABLE_ROOT=rsroot). Writes batches/<b>/evidence/.
set -u
: ${S:?}; W=$S/w22/wfb1/P2; b=$1; B=$W/batches/$b; E=$B/evidence; R=/home/user/FableDecomp
LT=$R/tools/decomp_pipeline/linux_lane/lane_tools
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
mkdir -p $E/objcmp $E/pk $E/callee $E/syms $E/name_gate
ln -sfn $B/rows $W/rows
for a in $(cat $B/rows.txt); do
  H=$(find $W/work/wd_${b}h -name "$a.obj" | head -1); N=$(find $W/work/wd_${b}n -name "$a.obj" | head -1)
  [ -n "$H" ] && [ -n "$N" ] || { echo "$a NO_OBJ" | tee -a $E/SUMMARY.txt; continue; }
  LEAF=$(grep -m1 -o '^// Leaf: .*' $B/rows/$a.cpp | sed 's|// Leaf: ||; s/[[:space:]]*$//')
  HLEAF=$(awk -F'\t' -v a=$a '$1==a{print $2}' $W/work/HEADLEAF.tsv)   # WN1A: HEAD self from the tracker (orig/ Leaf lines missing / partial)
  python3 $W/tools/objcmp569.py "$H" "$N" "$HLEAF" "$LEAF" > $E/objcmp/$a.txt 2>&1
  llvm-nm --defined-only "$H" | awk '{print $NF}' | sort -u > $E/syms/${a}_hdef.txt
  llvm-nm --defined-only "$N" | awk '{print $NF}' | sort -u > $E/syms/${a}_ndef.txt
  llvm-nm --undefined-only "$H" | awk '{print $NF}' | sort -u > $E/syms/${a}_hund.txt
  llvm-nm --undefined-only "$N" | awk '{print $NF}' | sort -u > $E/syms/${a}_nund.txt
  { echo "# defined: lost / gained"; diff $E/syms/${a}_hdef.txt $E/syms/${a}_ndef.txt | grep '^[<>]';
    echo "# undefined: lost / gained"; diff $E/syms/${a}_hund.txt $E/syms/${a}_nund.txt | grep '^[<>]'
    echo "# vt/dtor defs HEAD: $(grep -cE '^\?\?_[7GER]' $E/syms/${a}_hdef.txt) new: $(grep -cE '^\?\?_[7GER]' $E/syms/${a}_ndef.txt)"
    diff <(grep -E '^\?\?_[7GER]' $E/syms/${a}_hdef.txt) <(grep -E '^\?\?_[7GER]' $E/syms/${a}_ndef.txt) && echo "# VTDEF_EQUAL"
  } > $E/syms/${a}_diff.txt
  # the Leaf must be a symbol the new object defines (0x00BF7F70 lesson); a Leaf that is a substring is reported with its match
  m=$(grep -x -F -- "$LEAF" $E/syms/${a}_ndef.txt | head -3 | tr '\n' ' ')   # WN1A: exact match
  python3 $W/tools/nf.py xr $a "$N" > $E/callee/${a}_new.tsv 2>&1
  ln -sfn $B/orig $W/rows; python3 $W/tools/nf.py xr $a "$H" > $E/callee/${a}_head.tsv 2>&1; ln -sfn $B/rows $W/rows
  diff $E/callee/${a}_head.tsv $E/callee/${a}_new.tsv > $E/callee/${a}_diff.txt
  timeout 900 python3 $LT/pk_all/pk_all.py "$N" $a "--leaf=$LEAF" --tsv --merge-anon --fold-eg > $E/pk/pk_n_$a.txt 2>&1
  timeout 900 python3 $LT/pk_all/pk_all.py "$H" $a "--leaf=$HLEAF" --tsv --merge-anon --fold-eg > $E/pk/pk_h_$a.txt 2>&1
  dre=$(diff <(objdump -s -j .drectve "$H" 2>/dev/null | tail -n +5) <(objdump -s -j .drectve "$N" 2>/dev/null | tail -n +5) >/dev/null && echo DRECTVE_EQUAL || echo DRECTVE_DIFF)
  echo -e "$a\tleaf=[$LEAF] defined=[$m]\t$(tail -1 $E/objcmp/$a.txt)\t$dre\tneq_new=$(grep -c NEQ $E/pk/pk_n_$a.txt) neq_head=$(grep -c NEQ $E/pk/pk_h_$a.txt)\tcallee_diff=$(grep -c '^[<>]' $E/callee/${a}_diff.txt)" >> $E/SUMMARY.txt
done
ln -sfn $B/rows $W/rows
echo G569_DONE >> $E/SUMMARY.txt
