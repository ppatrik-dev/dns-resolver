#!/bin/bash
# DNS Filtering Automated Test Harness
# Usage: ./run_dns_tests.sh
# It will:
#   1. Start your DNS proxy: ./dns -s 8.8.8.8 -p 54321 -f domains.txt
#   2. Log output to dns.out
#   3. Run dns_trie_test.sh tests
#   4. Stop the DNS server after testing

SERVER=127.0.0.1
PORT=54321
BIN="../../dns"
DNS_CMD="$BIN -s 8.8.8.8 -p $PORT -f domains.log"
LOG_FILE="dns.out"
TEST_SCRIPT="./test.sh"

echo "============================================================"
echo "DNS Trie Test Runner"
echo "Server command: $DNS_CMD"
echo "Listening on  : $SERVER:$PORT"
echo "Log file      : $LOG_FILE"
echo "============================================================"
# Start DNS server in background and log output
echo "Starting DNS server..."
$DNS_CMD >"$LOG_FILE" 2>&1 &
DNS_PID=$!

# Clean up on exit or Ctrl+C
trap 'echo; echo "Cleaning up..."; kill $DNS_PID 2>/dev/null; wait $DNS_PID 2>/dev/null; echo "✅ DNS server stopped."; exit' INT TERM EXIT

# Wait for startup
sleep 2

# Verify DNS process is running
if ! ps -p "$DNS_PID" >/dev/null 2>&1; then
  echo "Failed to start DNS server. Check $LOG_FILE for details."
  exit 1
fi

echo "DNS server started (PID: $DNS_PID)"
echo "------------------------------------------------------------"

# Run the DNS trie test suite
if [[ -x "$TEST_SCRIPT" ]]; then
  echo "Running DNS test suite..."
  echo "------------------------------------------------------------"
  echo
  bash "$TEST_SCRIPT" "$SERVER" "$PORT"
  TEST_STATUS=$?
else
  echo "Test script not found or not executable: $TEST_SCRIPT"
  TEST_STATUS=1
fi

echo
echo "------------------------------------------------------------"
echo "Stopping DNS server (PID: $DNS_PID)..."
kill "$DNS_PID" >/dev/null 2>&1
wait "$DNS_PID" 2>/dev/null
trap - INT TERM EXIT

echo "DNS server stopped."
echo "------------------------------------------------------------"

if [[ $TEST_STATUS -eq 0 ]]; then
  echo "All tests completed successfully."
else
  echo "Some tests failed — check above output or dns.out."
fi
echo "============================================================"
