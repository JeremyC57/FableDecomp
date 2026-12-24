# waitlog.sh FILE PATTERN: ends when the line stands in the file (run in background)
while ! grep -qE "$2" "$1" 2>/dev/null; do sleep 5; done; grep -E "$2" "$1" | tail -2 | cut -c1-300
