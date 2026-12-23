#!/bin/bash
# kitcheck.sh KIT [KITDIR]: coordinator pre-queue checks
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; k=$1; K=${2:-$S/codex_review/kits/$k}
cd /home/user/FableDecomp; git fetch -q origin FullDecomp
echo "== $k $(du -sh $K|cut -f1)"
tail -n +2 $K/FILES.tsv | while IFS=$'\t' read a b c d e f; do if [ "$e" = replace ]; then h=$(git show FETCH_HEAD:"$a" 2>/dev/null | sha1sum | cut -c1-40); [ "$h" = "$f" ] && echo fresh || echo "STALE $a"; fi; done | sort | uniq -c
cut -f5 $K/FILES.tsv | tail -n +2 | sort | uniq -c | tr '\n' ' '; echo
find $K -size +400k -o -name '_work*' | sed 's/^/BAD /'
grep -rl '/tmp/claude' $K/README.md $K/stage $K/logs 2>/dev/null | sed 's/^/SCRATCH /'
# (2026-12-23) only lines the file does not have at HEAD count: a landed `volatile` (CUnknown::m_cRef, the vendor's own) is no new one
grep -rlE '__asm|\bnaked\b|\b_emit\b|volatile' $K/stage | while read -r f; do
  n=$(grep -E '__asm|\bnaked\b|\b_emit\b|volatile' "$f" | sed 's/[[:space:]]*$//' | sort); o=$(git show "HEAD:${f#$K/stage/}" 2>/dev/null | grep -E '__asm|\bnaked\b|\b_emit\b|volatile' | sed 's/[[:space:]]*$//' | sort)
  [ -n "$(comm -23 <(echo "$n") <(echo "$o"))" ] && echo "ASM? $f"; done
echo "gates_pass: $(grep -c "KIT_${k}_GATES_PASS" $K/logs/land_check.log 2>/dev/null)"
grep -n 'Queue subject' $K/README.md | cut -c1-220
cut -f1,2 $K/SELF_SYMBOLS.tsv | while IFS=$'\t' read a s; do grep -qF "$s" ghidra_out/egor_pdb_names.tsv ghidra_out/fablewin_pdb_names.tsv ghidra_out/egod_carved_names.tsv && echo pdb || echo "NOPDB $a $s"; done | sort | uniq -c
for h in $(cut -f1 $K/FILES.tsv | grep '^rebuild/include/'); do echo "--- hdr $h"; diff <(git show FETCH_HEAD:$h) $K/stage/$h | head -40; done
