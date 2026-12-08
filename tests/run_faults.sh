#!/usr/bin/env bash
# Init/cleanup fault-injection tests for codexion (Milestone 1, Step 1.5).
# Usage, from the repository root:  bash tests/run_faults.sh [number_of_coders]
#
# For every pthread_mutex_init and pthread_cond_init call made by the program,
# the script runs codexion once with that one call forced to fail, and checks:
#   - exit status 1 (no crash, no hang, no valgrind error)
#   - nothing on stdout, an error message on stderr
#   - every mutex/cond that was initialised was destroyed exactly once
#   - valgrind reports no leaks and no invalid memory access
# It also checks the normal run and a malloc failure (huge number_of_coders).
#
# Needs Linux (LD_PRELOAD). Uses valgrind when it is installed.

BIN="./codexion"
SHIM_SRC="tests/fault_inject.c"
SHIM="tests/fault_inject.so"
TIMEOUT_S=20
N="${1:-5}"
ARGS=("$N" 800 200 200 200 3 0 fifo)

if [ -t 1 ]; then
	GREEN=$'\033[32m'; RED=$'\033[31m'; DIM=$'\033[2m'; RESET=$'\033[0m'
else
	GREEN=""; RED=""; DIM=""; RESET=""
fi

if [ ! -x "$BIN" ]; then
	echo "Binary $BIN not found. Run make first." >&2
	exit 2
fi
if ! cc -shared -fPIC -Wall -Wextra -o "$SHIM" "$SHIM_SRC" -ldl; then
	echo "Could not build $SHIM from $SHIM_SRC." >&2
	exit 2
fi
SHIM_PATH="$(cd "$(dirname "$SHIM")" && pwd)/$(basename "$SHIM")"

VG=()
if command -v valgrind >/dev/null 2>&1; then
	USE_VG=1
else
	USE_VG=0
	echo "${DIM}valgrind not found: running without leak checks${RESET}"
fi

TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
OUT="$TMP/out"; ERR="$TMP/err"; REPORT="$TMP/report"; VG_LOG="$TMP/vg"
PASS=0
FAIL=0

# run_one <label> <expected exit> <fail func or ""> <fail at or "">
run_one()
{
	local label="$1" expect="$2" func="$3" at="$4" code problems=()
	local mc mi md cc_ ci cd

	rm -f "$REPORT" "$VG_LOG"
	if [ "$USE_VG" -eq 1 ]; then
		VG=(valgrind -q --leak-check=full --errors-for-leak-kinds=definite,indirect,possible
			--error-exitcode=42 --log-file="$VG_LOG")
	fi
	timeout "$TIMEOUT_S" env LD_PRELOAD="$SHIM_PATH" FAULT_REPORT="$REPORT" \
		FAIL_FUNC="$func" FAIL_AT="$at" "${VG[@]}" "$BIN" "${ARGS[@]}" >"$OUT" 2>"$ERR"
	code=$?

	case "$code" in
		124) problems+=("did not finish within ${TIMEOUT_S}s (infinite loop or deadlock?)") ;;
		42) problems+=("valgrind found leaks or invalid memory accesses") ;;
		134|139) problems+=("crashed (exit $code)") ;;
	esac
	[ "$code" -ne "$expect" ] && [ "$code" -ne 124 ] && [ "$code" -ne 42 ] \
		&& problems+=("exit status $code, expected $expect")
	[ -s "$OUT" ] && problems+=("printed on stdout: $(head -n 1 "$OUT")")
	[ "$expect" -ne 0 ] && [ ! -s "$ERR" ] && problems+=("no error message on stderr")
	if [ -s "$REPORT" ]; then
		read -r mc mi md cc_ ci cd <"$REPORT"
		[ "$mi" -ne "$md" ] && problems+=("mutexes: $mi initialised, $md destroyed")
		[ "$ci" -ne "$cd" ] && problems+=("conds: $ci initialised, $cd destroyed")
	elif [ "$code" -ne 124 ]; then
		problems+=("program did not exit normally (no init/destroy report)")
	fi

	if [ "${#problems[@]}" -eq 0 ]; then
		PASS=$((PASS + 1))
		printf '%sPASS%s  %-38s %s%s%s\n' "$GREEN" "$RESET" "$label" \
			"$DIM" "$(head -n 1 "$ERR")" "$RESET"
	else
		FAIL=$((FAIL + 1))
		printf '%sFAIL%s  %-38s\n' "$RED" "$RESET" "$label"
		printf '      - %s\n' "${problems[@]}"
		[ -s "$ERR" ] && printf '      stderr: %s\n' "$(head -n 1 "$ERR")"
		if [ -s "$VG_LOG" ]; then
			grep -E "Invalid|uninitialised|definitely lost|indirectly lost|possibly lost" \
				"$VG_LOG" | head -n 3 | sed 's/^==[0-9]*== /      valgrind: /'
		fi
	fi
}

echo "== Normal run (${ARGS[*]})"
run_one "no failure" 0 "" ""
if [ ! -s "$REPORT" ]; then
	echo "The normal run did not finish, so the failure points cannot be counted."
	exit 1
fi
read -r MUTEX_CALLS _ _ COND_CALLS _ _ <"$REPORT"
echo "${DIM}   $MUTEX_CALLS pthread_mutex_init calls, $COND_CALLS pthread_cond_init calls${RESET}"

echo "== pthread_mutex_init fails"
for ((k = 1; k <= MUTEX_CALLS; k++)); do
	run_one "call $k of $MUTEX_CALLS fails" 1 pthread_mutex_init "$k"
done

echo "== pthread_cond_init fails"
for ((k = 1; k <= COND_CALLS; k++)); do
	run_one "call $k of $COND_CALLS fails" 1 pthread_cond_init "$k"
done

echo "== malloc fails (huge number_of_coders, no valgrind)"
timeout "$TIMEOUT_S" "$BIN" 2147483647 800 200 200 200 3 0 fifo >"$OUT" 2>"$ERR"
code=$?
if [ "$code" -eq 1 ] && [ ! -s "$OUT" ] && [ -s "$ERR" ]; then
	PASS=$((PASS + 1))
	printf '%sPASS%s  %-38s %s%s%s\n' "$GREEN" "$RESET" "2147483647 coders" \
		"$DIM" "$(head -n 1 "$ERR")" "$RESET"
else
	FAIL=$((FAIL + 1))
	printf '%sFAIL%s  %-38s exit=%s, expected 1 with a message on stderr\n' \
		"$RED" "$RESET" "2147483647 coders" "$code"
fi

echo
echo "Passed: $PASS   Failed: $FAIL"
[ "$FAIL" -eq 0 ]
