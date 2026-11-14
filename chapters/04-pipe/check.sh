set -eu
out=$(build/04-pipe)
echo "$out"
grep -q 'received=hello pipe bytes=10 eof=yes' <<< "$out"
