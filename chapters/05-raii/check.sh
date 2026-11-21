set -eu
out=$(build/05-raii)
echo "$out"
grep -q 'inside=open' <<< "$out"
grep -q 'after=closed' <<< "$out"
