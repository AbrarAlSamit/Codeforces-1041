for((i=1;;i++)); do
    echo $i
    ./gen $i > in
    diff -w <(./e < in) <(./eac < in) || break
done