#!/bin/sh
# Usage : sh tests/run_tests.sh ./maze   (depuis la racine du projet)
BIN=${1:-./maze}
OUT=/tmp/maze_test.html
ok=0; ko=0

check() {
    desc=$1; shift
    if "$@" >/dev/null 2>&1; then echo "OK   $desc"; ok=$((ok+1))
    else echo "ECHEC $desc"; ko=$((ko+1)); fi
}
check_fail() {
    desc=$1; shift
    "$@" >/dev/null 2>&1; rc=$?
    if [ $rc -ne 0 ] && [ $rc -lt 128 ]; then echo "OK   $desc (refus propre, code $rc)"; ok=$((ok+1))
    else echo "ECHEC $desc (code $rc)"; ko=$((ko+1)); fi
}

for size in "1 1" "1 5" "5 1" "2 2" "10 10" "30 50" "200 200"; do
    check "taille $size" $BIN $size $OUT
    check "  html contient un svg ($size)" grep -q "<svg" $OUT
done
check "taille maximale 500 500" $BIN 500 500 $OUT
check_fail "taille 0 0"                  $BIN 0 0 $OUT
check_fail "taille negative"             $BIN -3 5 $OUT
check_fail "texte a la place de N"       $BIN abc 5 $OUT
check_fail "taille 501 (trop grande)"    $BIN 501 5 $OUT
check_fail "arguments manquants"         $BIN
check_fail "fichier non ecrivable"       $BIN 5 5 /dossier/inexistant/x.html

echo "--- $ok OK, $ko echec(s)"
[ $ko -eq 0 ]
