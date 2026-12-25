env -i HOME=$HOME PATH=$PATH bash $S/lanes/GATE/tools/gates_t.sh "$@" > $S/lanes/GATE/gates.log 2>&1; tail -12 $S/lanes/GATE/gates.log | cut -c1-400
