# restore.sh : puts every file of rebuild/ and ghidra_out/ and docs/ that differs from HEAD back to HEAD's text, one by one, and lists new files (not removed)
cd "$W" || exit 1
git status --porcelain -- rebuild ghidra_out docs | grep "^ M" | cut -c4- | while read -r f; do git cat-file --filters "HEAD:$f" > "$f"; done
# new files of a kit's new rows (newrow.py wrote their names): out of the worktree, one by one, only when git does not know them
[ -s "$L/newfiles.lst" ] && while read -r f; do case "$f" in rebuild/src/compiled/*.cpp|rebuild/tests/*_test.cpp|ghidra_out/labels_kits_C_*.tsv) [ -f "$f" ] && ! git ls-files --error-unmatch "$f" > /dev/null 2>&1 && rm -- "$f";; esac; done < "$L/newfiles.lst"
git status --short -- rebuild ghidra_out docs
