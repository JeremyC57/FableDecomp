# localmodels.sh : ship.sh's test for new row-local class models, run on the worktree edits (HEAD against the working text), before a build
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED1.env
lm() { sed -E 's://.*$::' | grep -oE '(^|[^A-Za-z0-9_<,])(struct|class) +[A-Za-z_][A-Za-z0-9_]*\s*(:[^:{;][^{;]*)?\{' | sed -E 's/^.*(struct|class) +([A-Za-z0-9_]+).*/\2/' | sort -u; }
for f in $(git diff --name-only HEAD -- rebuild/src); do for c in $(comm -23 <(lm < $f) <(git show HEAD:$f | lm)); do h=$(ls rebuild/include/engine/$c.h rebuild/include/engine/*_$c.h rebuild/include/libpk/$c.h 2>/dev/null | head -1); echo "$(basename $f .cpp | grep -oE '[0-9a-f]{8}$') $c ${h:+HEADER $h}"; done; done
