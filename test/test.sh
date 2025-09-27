# test.sh

ROOTDIR=..

./"$ROOTDIR"/dns -s 8.8.8.8 -p 53 \
    -f trie-tests/domains.txt > trie-tests/trie.yaml