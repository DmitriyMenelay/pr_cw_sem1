#!/usr/bin/env bash
set -euo pipefail

BIN="${1:-./cw}"

run_case() {
    local name="$1"
    local input="$2"
    local expected="${3:-}"

    echo "=== Running: $name ==="
    local out
    out="$(printf '%s\n\n' "$input" | "$BIN")"
    printf '%s\n' "$out"

    if [ -n "$expected" ] && [ "$out" != "$expected" ]; then
        echo "FAIL [$name]: unexpected output"
        echo "Expected:"
        printf '%s\n' "$expected"
        echo "Got:"
        printf '%s\n' "$out"
        return 1
    fi
}

test_dupl_and_empty_sent() {
    run_case "dupl_and_emptySent" $'0\n\n   Привёт. приВЁТ. How are you? ab c! ab\nc! GO1DA!!!   \n'
}

test_empty_sent() {
    run_case "empty_sent" $'0\nHello. . World.\n'
}

test_for_command1_1() {
    run_case "test_for_command1" $'1\n  \t \nПривеТ кАК тВоИ дела?    Its MY COURSE wOrK. . !! $fdsA Adjh&\n ЁптА! 0ghbD СигmA MomeНТ! A.\n'
}

test_for_command2_1() {
    run_case "test_for_command2_1" $'2\nOne two three. Four words. A b c d e f. Solo.\n'
}

test_for_command2_2() {
    run_case "test_for_command2_2" $'2\n Вывести. Do not print! ).    \n*\n . .!. Это. A B C D E F ж з и? sen\ntence.\n'
}

test_for_command3_1() {
    run_case "test_for_command3_1" $'3\n One two. Solo. Red blue green. Cat dog.\n'
}

test_for_command3_2() {
    run_case "test_for_command3_2" $'3\n Первый.   Второй. тре тий. три\nтий. 123. 321! 1. 3. 7. \n    hello! world.\n'
}

test_for_command4_1() {
    run_case "test_for_command4_1" $'4\n  Digits 121. Code 20.\n'
}

test_for_command4_2() {
    run_case "test_for_command4_2" $'4\n  He11111lo 23456. Ми111111111111р! за77888999ло    .\n'
}

test_for_command5_1() {
    run_case "test_for_command5_1" $'5\nдомой кот.\nКот спит. Пёс, кот идёт домой.\n'
}

test_for_command9_1() {
    run_case "test_for_command5_1" $'9\nbb cc. aa dd. z. aaa b. \n'
}
main() {
    test_dupl_and_empty_sent
    test_empty_sent
    test_for_command1_1
    test_for_command2_1
    test_for_command2_2
    test_for_command3_1
    test_for_command3_2
    test_for_command4_1
    test_for_command4_2
    test_for_command5_1
    test_for_command9_1
    echo "All tests finished."
}

main "$@"
