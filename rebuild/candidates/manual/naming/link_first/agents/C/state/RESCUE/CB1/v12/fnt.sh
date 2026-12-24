source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $L/mbt; export W=$L/mbt FABLE_ROOT=$L/mbt FABLE_REPO=$L/mbt PYTHONPATH=$L/t
for v in "$@"; do timeout 600 bash $L/t/tr.sh $L/v12/cbf.$v $v | cut -c1-170; done > $L/v12/fnt.log 2>&1; echo FNT DONE >> $L/v12/fnt.log
