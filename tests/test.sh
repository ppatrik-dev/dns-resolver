#!/bin/bash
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
}

for test_suite in "${TEST_SUITES[@]}"; do
    cd "$test_suite" && run_test_suite "$test_suite" "$TEST_SCRIPT" && cd ..
done