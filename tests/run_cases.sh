#!/usr/bin/env bash
# Argument validation tests for codexion (Milestone 1, Step 1.3).
# Usage, from the repository root:  bash tests/run_cases.sh
#
# A "reject" case passes when the program exits with a non-zero status,
# prints nothing on stdout and prints an error message on stderr.
# An "accept" case passes when the program exits with status 0.

BIN="./codexion"
TIMEOUT_S=5
VALID=(5 800 200 200 200 3 0 fifo)
NAMES=("number_of_coders" "time_to_burnout" "time_to_compile" "time_to_debug"
       "time_to_refactor" "number_of_compiles_required" "dongle_cooldown")

if [ -t 1 ]; then
	GREEN=$'\033[32m'; RED=$'\033[31m'; DIM=$'\033[2m'; RESET=$'\033[0m'
else
	GREEN=""; RED=""; DIM=""; RESET=""
fi

if [ ! -x "$BIN" ]; then
	echo "Binary $BIN not found. Run make first." >&2
	exit 2
fi

if command -v timeout >/dev/null 2>&1; then
	RUN=(timeout "$TIMEOUT_S")
else
	RUN=()
fi

PASS=0
FAIL=0
OUT_FILE=$(mktemp)
ERR_FILE=$(mktemp)
trap 'rm -f "$OUT_FILE" "$ERR_FILE"' EXIT

# run_case <label> <accept|reject> <args...>
run_case()
{
	local label="$1" expect="$2" code ok=0
	shift 2
	"${RUN[@]}" "$BIN" "$@" >"$OUT_FILE" 2>"$ERR_FILE"
	code=$?
	if [ "$expect" = "reject" ]; then
		[ "$code" -ne 0 ] && [ ! -s "$OUT_FILE" ] && [ -s "$ERR_FILE" ] && ok=1
	else
		[ "$code" -eq 0 ] && ok=1
	fi
	if [ "$ok" -eq 1 ]; then
		PASS=$((PASS + 1))
		printf '%sPASS%s  %-45s exit=%-3s %s%s%s\n' "$GREEN" "$RESET" \
			"$label" "$code" "$DIM" "$(head -n 1 "$ERR_FILE")" "$RESET"
	else
		FAIL=$((FAIL + 1))
		printf '%sFAIL%s  %-45s exit=%-3s expected %s\n' "$RED" "$RESET" \
			"$label" "$code" "$expect"
		[ -s "$OUT_FILE" ] && printf '      stdout: %s\n' "$(head -n 1 "$OUT_FILE")"
		[ -s "$ERR_FILE" ] && printf '      stderr: %s\n' "$(head -n 1 "$ERR_FILE")"
		[ "$code" -eq 124 ] && printf '      (killed after %ss timeout)\n' "$TIMEOUT_S"
	fi
}

# with_arg <position 1-8> <value>: prints the valid argument list with one
# argument replaced, one per line, so it can be read into an array.
with_arg()
{
	local pos="$1" value="$2" i
	for i in "${!VALID[@]}"; do
		if [ $((i + 1)) -eq "$pos" ]; then
			printf '%s\n' "$value"
		else
			printf '%s\n' "${VALID[$i]}"
		fi
	done
}

# case_arg <label> <accept|reject> <position> <value>
case_arg()
{
	local args=()
	mapfile -t args < <(with_arg "$3" "$4")
	run_case "$1" "$2" "${args[@]}"
}

echo "== Baseline"
run_case "valid: ${VALID[*]}" accept "${VALID[@]}"
run_case "valid with edf" accept 5 800 200 200 200 3 0 edf

echo "== Argument count"
run_case "no arguments" reject
run_case "7 arguments" reject "${VALID[@]:0:7}"
run_case "9 arguments" reject "${VALID[@]}" 42

echo "== Number format (on number_of_coders)"
case_arg "abc" reject 1 "abc"
case_arg "-5" reject 1 "-5"
case_arg "5abc" reject 1 "5abc"
case_arg "+5" reject 1 "+5"
case_arg "empty string" reject 1 ""
case_arg "' 5' (leading space)" reject 1 " 5"
case_arg "'5 ' (trailing space)" reject 1 "5 "
case_arg "2147483647 (INT_MAX) on cooldown" accept 7 "2147483647"
case_arg "2147483648 (INT_MAX + 1)" reject 1 "2147483648"
case_arg "99999999999999999999 (20 digits)" reject 1 "99999999999999999999"

echo "== Zero on each numeric argument"
ZERO_EXPECT=(reject reject accept accept accept reject accept)
for i in 0 1 2 3 4 5 6; do
	case_arg "0 ${NAMES[$i]}" "${ZERO_EXPECT[$i]}" $((i + 1)) "0"
done

echo "== Edge values"
case_arg "1 coder" accept 1 "1"

echo "== Scheduler"
case_arg "FIFO" reject 8 "FIFO"
case_arg "'edf ' (trailing space)" reject 8 "edf "
case_arg "lifo" reject 8 "lifo"
case_arg "empty scheduler" reject 8 ""

echo
echo "Passed: $PASS   Failed: $FAIL"
[ "$FAIL" -eq 0 ]
