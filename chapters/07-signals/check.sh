set -eu
out=$(mktemp)
pid=
trap 'if [[ -n "$pid" ]]; then kill "$pid" 2>/dev/null || :; wait "$pid" 2>/dev/null || :; fi; rm -f "$out"' EXIT
build/07-signals > "$out" &
pid=$!
for ((i=0; i<100; i++)); do
  if grep -q ready "$out"; then break; fi
  sleep 0.02
done
grep -q ready "$out"
kill -TERM "$pid"
wait "$pid"
pid=
cat "$out"
grep -q 'cleanup complete' "$out"
