for r in "$@"; do bash one.sh v/$r.cpp 2>&1 | bash flt.sh | grep -v '# leaf'; done
