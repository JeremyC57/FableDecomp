L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; while ! grep -q '^ALL' $L/r/$1; do sleep 2; done; shift; exec "$@"
