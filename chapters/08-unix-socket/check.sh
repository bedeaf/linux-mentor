set -eu
out=$(build/08-unix-socket)
echo "$out"
grep -q 'reply=HELLO LINUX' <<< "$out"
