# restore.sh : puts every file of rebuild/ and ghidra_out/ and docs/ that differs from HEAD back to HEAD's text, one by one, and lists new files (not removed)
cd "$W" || exit 1
git status --porcelain -- rebuild ghidra_out docs | grep "^ M" | cut -c4- | while read -r f; do git cat-file --filters "HEAD:$f" > "$f"; done
git status --short -- rebuild ghidra_out docs
