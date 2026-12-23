# restore.sh : puts every file of rebuild/ and ghidra_out/ and docs/ that differs from HEAD back to HEAD's text, one by one, and lists new files (not removed)
cd "$W" || exit 1
git diff --name-only -- rebuild ghidra_out docs | while read -r f; do git show "HEAD:$f" > "$f"; done
git status --short -- rebuild ghidra_out docs
