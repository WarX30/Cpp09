
#!/usr/bin/env bash

set -u

PROGRAM="./PmergeMe"
PASSED=0
FAILED=0

test_case()
{
    local description="$1"
    shift

    local output
    local after
    local expected
    local actual

    output=$("$PROGRAM" "$@" 2>&1) || {
        echo "[FAIL] $description — programme en erreur"
        FAILED=$((FAILED + 1))
        return
    }

    # Supprimer les éventuelles séquences ANSI de couleur.
    output=$(printf '%s\n' "$output" | sed -E 's/\x1B\[[0-9;]*[[:alpha:]]//g')

    after=$(printf '%s\n' "$output" |
        sed -n 's/^After:[[:space:]]*//p')

    if [ -z "$after" ]; then
        echo "[FAIL] $description — sortie After introuvable"
        FAILED=$((FAILED + 1))
        return
    fi

    expected=$(printf '%s\n' "$@" | sort -n | paste -sd' ' -)
    actual=$(printf '%s\n' "$after" | xargs)

    if [ "$actual" = "$expected" ]; then
        echo "[PASS] $description"
        PASSED=$((PASSED + 1))
    else
        echo "[FAIL] $description"
        echo "  Expected: $expected"
        echo "  Actual:   $actual"
        FAILED=$((FAILED + 1))
    fi
}

if [ ! -x "$PROGRAM" ]; then
    echo "Erreur : $PROGRAM introuvable ou non exécutable."
    exit 1
fi

echo "===== TESTS DETERMINISTES ====="

test_case "Un élément" 42
test_case "Deux éléments" 2 1
test_case "Déjà trié" 1 2 3 4 5 6 7 8 9 10
test_case "Ordre inverse" 10 9 8 7 6 5 4 3 2 1
test_case "Tous identiques" 5 5 5 5 5 5 5
test_case "Doublons" 4 4 2 2 1 1 3 3
test_case "Nombre impair" 8 3 7 2 6 1 5 4 2
test_case "Nombre pair" 9 4 7 2 6 1 5 3 8 10

echo
echo "===== TESTS ALEATOIRES ====="

for n in 3 4 5 10 20 21 22 31 32 63 64 100 500 1000 3000
do
    values=($(shuf -r -i 1-100 -n "$n"))
    test_case "$n éléments aléatoires" "${values[@]}"
done

echo
echo "===== BILAN ====="
echo "Réussis : $PASSED"
echo "Échoués : $FAILED"

if [ "$FAILED" -ne 0 ]; then
    exit 1
fi

exit 0
