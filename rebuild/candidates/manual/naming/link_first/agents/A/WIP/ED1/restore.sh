# restore.sh : puts every file of rebuild/ and ghidra_out/ and docs/ that differs from HEAD back to HEAD's text, one by one, and lists new files (not removed)
cd "$W" || exit 1
if [ -z "$FABLE_RUN" ] && [ -e "$S/lanes/ED1/run_kit.lock" ] && ! flock -n "$S/lanes/ED1/run_kit.lock" true; then echo "restore.sh: a kit run holds the worktree, nothing done"; exit 3; fi
git status --porcelain -- rebuild ghidra_out docs | grep "^ M" | cut -c4- | while read -r f; do git cat-file --filters "HEAD:$f" > "$f"; done
git status --short -- rebuild ghidra_out docs
