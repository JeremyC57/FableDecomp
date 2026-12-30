grep -vE '^ *$|GATE2 OK|# leaf|^    (NOADDR|EQ)\s.*pickany|retail .* OK notes 0|\?\?_G bytes EQ' "$@" | cut -c1-${C:-230}
