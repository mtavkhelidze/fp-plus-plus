#!/usr/bin/env bash
# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

set -eu
export LC_ALL=C
cd "$(dirname "$0")"

target=${1:-.}
target=${target#test/failure/}
if (( $# > 1 )) || [[ ! -e "$target" ]]; then
    echo "Usage: fail.sh [directory | file.cpp] (relative to test/failure)" >&2
    exit 2
fi

# Match the diagnostic itself. The compiler can also echo the @fail comment.
matches_error() {
    awk -v file="$1" '
        FILENAME != "-" {
            if (match($0, /\/\/[ \t]*@fail(-note)?[ \t]+/)) {
                markers++
                line = FNR
                note = index($0, "@fail-note")
                expected = substr($0, RSTART + RLENGTH)
            }
            next
        }
        # For a failed constraint the error can be in a library header.
        note && index($0, file ":" line ":") == 1 && /: (error:|note:| *required from)/ {
            at_use = 1
        }
        # GCC names a compound concept in its constraint trace.
        note && /: note: |required for the satisfaction of |the expression .* evaluated to / && index($0, expected) {
            advice = 1
        }
        # GCC reports a deduction failure heading before the actual error.
        note && /: error: class template argument deduction failed:$/ { next }
        /: (fatal )?error: / {
            errors++
            if (index($0, file ":" line ":") == 1 && sub(/^.*: error: /, "")) {
                matched = index($0, expected)
            }
        }
        END {
            if (note) matched = at_use && advice
            exit !(markers == 1 && expected != "" && errors == 1 && matched)
        }
    ' "$1" -
}

passed=0
failed=0
while IFS= read -r -d '' src; do
    if log=$("${CXX:-c++}" -std=c++20 -I../.. -fsyntax-only \
        -fdiagnostics-color=never "$src" 2>&1); then
        echo "FAIL $src compiled successfully" >&2
    elif matches_error "$src" <<< "$log"; then
        echo "PASS $src"
        ((passed += 1))
        continue
    else
        echo "FAIL $src expected one error matching the marked diagnostic" >&2
        echo "$log" >&2
    fi
    ((failed += 1))
done < <(find "$target" -type f -name '*.cpp' -print0)

if (( passed + failed == 0 )); then
    echo "No compile-failure tests found in $target" >&2
    exit 2
fi
echo "$passed passed, $failed failed"
(( failed == 0 ))
