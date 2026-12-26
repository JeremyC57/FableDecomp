# tt.sh ADDR... : try2 with a short result per row
bash $L/tools/try2.sh "$@" 2>&1 | grep -E " bytes |not emitted|error|fatal" | sed -E 's/Z:.*compiled.//;s/^([^ ]{60})[^ ]*/\1/' | cut -c1-210
