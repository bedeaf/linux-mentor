set -eu
out=$(build/06-mmap)
echo "$out"
grep -q 'private_view=Xbc file=abc' <<< "$out"
grep -q 'shared_view=Ybc file=Ybc' <<< "$out"
