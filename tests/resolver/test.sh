#!/bin/bash
# DNS Resolver Test Suite Script
# Usage: ./test.sh [DNS_IP] [DNS_PORT]
# Example: ./test.sh 127.0.0.1 54321

SERVER=${1:-127.0.0.1}
PORT=${2:-54321}
UPSTREAM="8.8.8.8"
DOMAIN="google.com"
OPTIONS=""

RESOLVER_TESTS=(
  "SERVER_IPV4,${SERVER},8.8.8.8,${DOMAIN},${OPTIONS},NOERROR"
  "SERVER_IPV6,${SERVER},2001:4860:4860::8888,${DOMAIN},${OPTIONS},NOERROR"
  "SERVER_HOSTNAME,${SERVER},one.one.one.one,${DOMAIN},${OPTIONS},NOERROR"
  "SERVER_TIMEOUT,${SERVER},192.0.2.1,${DOMAIN},${OPTIONS},SERVFAIL"
  "CLIENT_IPV6,::1,${UPSTREAM},${DOMAIN},-6,NOERROR"
)

# Colors
GREEN="\e[32m"
RED="\e[31m"
YELLOW="\e[33m"
BLUE="\e[34m"
CYAN="\e[36m"
RESET="\e[0m"

echo -e "${CYAN}DNS Resolver Test Suite${RESET}"
echo -e "Testing via server: ${YELLOW}${SERVER}:${PORT}${RESET}"
echo "------------------------------------------------------------"
echo

# Counters
total=0
pass=0
fail=0

run_dns_program() {
  local upstream="$1"

  # Start DNS server in background and log output
  ../../dns -s "$upstream" -p $PORT -f domains.log > dns$((total + 1)).out 2>&1 &
  DNS_PID=$!

  # Clean up on exit or Ctrl+C
  trap 'kill $DNS_PID 2>/dev/null; wait $DNS_PID 2>/dev/null; exit' INT TERM EXIT

  # Wait for startup
  # sleep 1

  # Verify DNS process is running
  if ! ps -p "$DNS_PID" >/dev/null 2>&1; then
    echo "Failed to start DNS server. Check $LOG_FILE for details."
    exit 1
  fi
}

# Helper: normalize domain (lowercase, strip trailing dots/spaces)
normalize_domain() {
  echo "$1" | tr '[:upper:]' '[:lower:]' | sed -E 's/\.+$//; s/ +//g'
}

# Function: get DNS status from dig output
get_status() {
  local domain="$1"
  local server="$2"
  local options="$3"

  dig @"$server" $options -p "$PORT" "$domain" A +noall +comments 2>/dev/null \
    | awk '/status:/{print $6}' \
    | tr -d ';,' \
    | tr -d '\r'
}

### Helper to print results
print_result() {
  local name="$1"
  local domain="$2"
  local status="$3"
  local expected="$4"

  if [[ "$status" == "$expected" ]]; then
    echo -e "${GREEN}PASS${RESET}\t$name $domain → $status"
    pass=$((pass + 1))
  else
    echo -e "${RED}FAIL${RESET}\t$name $domain → Unexpectedly $status"
    fail=$((fail + 1))
  fi

  total=$((total + 1))
}

### Test resolver
echo -e "${BLUE}[*] Testing resolver functionality${RESET}"
for test in "${RESOLVER_TESTS[@]}"; do
  IFS=',' read -r name server upstream domain options expected <<< "$test"

  run_dns_program "$upstream"
  status=$(get_status "$domain" "$server" "$options")
  print_result "$name" "$domain" "$status" "$expected"
done
echo

### Summary
echo "------------------------------------------------------------"
echo -e "${GREEN}Passed:${RESET} $pass"
echo -e "${RED}Failed:${RESET} $fail"
echo "------------------------------------------------------------"
echo -e "Total Tests: ${BLUE}$total${RESET}"
echo "------------------------------------------------------------"
