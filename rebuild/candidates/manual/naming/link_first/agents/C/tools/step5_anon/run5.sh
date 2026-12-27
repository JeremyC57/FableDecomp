#!/bin/bash
# run5.sh KITDIR(helper folder: the lane's or gp5/kit) RUNDIR LVROOT OWNHEAD ROW...: step 5 of that folder's land_check.sh alone, its own text from `step 5` to `step 6`, on given objects. Tables are HEAD's (cwd = wt_coord, read only), kit = C_CTCLIST_1
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd ${TREE5:-$S/wt_coord}; export FABLE_ROOT=$PWD FABLE_REPO=$PWD W=$PWD PYTHONDONTWRITEBYTECODE=1
KT=$1; RUN=$2; LV=$3; OH=$4; shift 4; NR=$KITS/${KIT5:-C_CTCLIST_1}; LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; export GATE_JOBS=2; mkdir -p $RUN; ln -sfn $LV $RUN/lv; ln -sfn $OH $RUN/own_head; rm -f $RUN/PK_DEBT_* $RUN/HARMLESS_*
awk '/^step 5$/{p=1} /^step 6$/{p=0} p' $KT/land_check.sh | sed 's#\$LC/kit/debt_changed.py#$KT/debt_changed.py#g' > $RUN/step5.sh; L=$RUN; rows="${ROWS5:-}"; owners="$*"
step() { :; }; stop() { echo "CHAIN_STOP $*"; exit 1; }; ostop=""
eval "$(sed -n '/^plan() {/,/^}/p' $KT/land_check.sh)"
set -u -o pipefail; . $RUN/step5.sh; echo "STEP5 PASSED"
