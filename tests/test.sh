#!/bin/bash
# DNS Test Runner
# Usage: ./test.sh
# For each test suite it will:
#   1. Move to test suite directory
#   2. Start dns program
#   3. Log output to dns.out
#   4. Run test suite script
#   5. Stop the dns program

SERVER=127.0.0.1
PORT=54321
BIN="../../dns"
DNS_CMD="$BIN -s 8.8.8.8 -p $PORT -f domains.log"
LOG_FILE="dns.out"
TEST_SCRIPT="test.sh"
TEST_SUITES=("trie" "query")

echo "============================================================"
echo "DNS Test Runner"
echo "Server command: $DNS_CMD"
echo "Listening on  : $SERVER:$PORT"
echo "Log file      : $LOG_FILE"
echo "Test suite    : ${TEST_SUITES[@]}"
echo "============================================================"

run_test_suite() {
    local test_script=$1

    # Start DNS server in background and log output
    $DNS_CMD >"$LOG_FILE" 2>&1 &
    DNS_PID=$!

    # Clean up on exit or Ctrl+C
    trap 'kill $DNS_PID 2>/dev/null; wait $DNS_PID 2>/dev/null; exit' INT TERM EXIT

    # Wait for startup
    sleep 2

    # Verify DNS process is running
    if ! ps -p "$DNS_PID" >/dev/null 2>&1; then
    echo "Failed to start DNS server. Check $LOG_FILE for details."
    exit 1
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
}

for test_suite in "${TEST_SUITES[@]}"; do
    cd "$test_suite" && run_test_suite $TEST_SCRIPT && cd ..
done