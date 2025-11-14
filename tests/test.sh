#!/usr/bin/env bash
# DNS Test Runner
# Usage: ./test.sh trie query resolver
# For each test suite it will:
#   1. Move to test suite directory
#   2. Start dns program
#   3. Log output to dns.out
#   4. Run test suite script
#   5. Stop the dns program

SERVER=127.0.0.1
PORT=54321
BIN="../../dns"
DNS_CMD="$BIN -s 8.8.8.8 -p $PORT -f domains.log -v"
DNS_PID=""
LOG_FILE="dns.out"
TEST_SCRIPT="test.sh"

# If no args, default to these
if [ $# -eq 0 ]; then
    TEST_SUITES=("trie" "query" "resolver")
else
    TEST_SUITES=("$@")
fi

echo "============================================================"
echo "DNS Test Runner"
echo "Server command: $DNS_CMD"
echo "Listening on  : $SERVER:$PORT"
echo "Log file      : $LOG_FILE"
echo "Test suite    : ${TEST_SUITES[@]}"
echo "============================================================"

run_dns_program() {
    # Start DNS server in background and log output
    $DNS_CMD >"$LOG_FILE" 2>&1 &
    local dns_pid=$!

    # Wait for startup
    sleep 1

    # Verify DNS process is running
    if ! ps -p "$dns_pid" >/dev/null 2>&1; then
        echo "Failed to start DNS server. Check $LOG_FILE for details."
        exit 1
    fi

    DNS_PID=$dns_pid
}

stop_dns_program() {
  local pid="$1"
  if [[ -n "$pid" ]] && ps -p "$pid" >/dev/null 2>&1; then
    kill "$pid" 2>/dev/null

    # Wait up to 5 seconds for it to exit
    for i in {1..5}; do
      if ! ps -p "$pid" >/dev/null 2>&1; then
        break
      fi
      sleep 1
    done

    # Force kill if still running
    if ps -p "$pid" >/dev/null 2>&1; then
      echo "Process $pid did not exit, sending SIGKILL..."
      kill -9 "$pid" 2>/dev/null
    fi

    # Ensure PID is reaped
    wait "$pid" 2>/dev/null || true
  fi
}

run_test_suite() {
    local test_suite=$1
    local test_script=$2

    if [[ "$test_suite" != "resolver" ]]; then
        run_dns_program
    fi

    # Run the test script
    if [[ -x "$test_script" ]]; then
    echo
    bash "$test_script" "$SERVER" "$PORT"
    TEST_STATUS=$?
    else
    echo "Test script not found or not executable: $test_script"
    TEST_STATUS=1
    fi

    if [[ "$test_suite" != "resolver" ]]; then
        stop_dns_program $DNS_PID
    fi
}

for test_suite in "${TEST_SUITES[@]}"; do
    cd "$test_suite" && run_test_suite "$test_suite" "$TEST_SCRIPT" && cd ..
done