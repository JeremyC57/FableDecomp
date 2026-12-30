# source env1.sh : the surroundings of all scripts here. S = the scratchpad (its wine/env.sh is read), W = tree of the head (default $S/wt_coord). Set S (and W) first when yours differ.
_h=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
[ -n "$S" ] || S=$(cd "$_h" && while [ "$PWD" != / ] && [ ! -f wine/env.sh ]; do cd ..; done; pwd)
[ -f "$S/wine/env.sh" ] || echo "env1.sh: no $S/wine/env.sh: export S=<scratchpad> first"
_s=$S; _w=$W; source "$S/wine/env.sh"; export S=$_s W=${_w:-$_s/wt_coord}
export FABLE_ROOT=$W FABLE_REPO=$W FABLE_EXE="${FABLE_EXE:-$S/dl/game/Fable The Lost Chapters/Fable.exe}" PYTHONDONTWRITEBYTECODE=1
cd "$_h"
