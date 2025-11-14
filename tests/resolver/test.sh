#!/usr/bin/env bash
# DNS Resolver Test Suite Script
# Usage: ./test.sh [DNS_IP] [DNS_PORT]
# Example: ./test.sh 127.0.0.1 54321

SERVER=${1:-127.0.0.1}
PORT=${2:-54321}
FILE="domains.log"
UPSTREAM="8.8.8.8"
DOMAIN="google.com"
OPTIONS="+noedns +nodnssec"
DNS_PID=""

RESOLVER_TESTS=(
  "SERVER_IPV4,${SERVER},8.8.8.8,${DOMAIN},${OPTIONS},NOERROR"
  "SERVER_IPV6,${SERVER},2001:4860:4860::8888,${DOMAIN},${OPTIONS},NOERROR"
  "SERVER_HOSTNAME,${SERVER},one.one.one.one,${DOMAIN},${OPTIONS},NOERROR"
  "SERVER_TIMEOUT,${SERVER},192.0.2.1,${DOMAIN},${OPTIONS},SERVFAIL"
  "CLIENT_IPV6,::1,${UPSTREAM},${DOMAIN},-6 ${OPTIONS},NOERROR"
  "EDNS_AND_DNSSEC,${SERVER},${UPSTREAM},${DOMAIN},,NOERROR"
  "FILTERED,${SERVER},${UPSTREAM},myads.company,$OPTIONS,NXDOMAIN"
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
  local upstream="${1:-$UPSTREAM}"
  local file="${2:-$FILE}"
  local valgrind="${3:-}"

  local cmd="../../dns"

  if [[ -n "$valgrind" ]]; then
    cmd="$valgrind $cmd"
  fi

  # Start DNS in background
  $cmd -s "$upstream" -p "$PORT" -f $file -v > "dns$((total + 1)).out" 2>&1 &
  local dns_pid=$!

  # Wait for it to start
  sleep 1

  # Verify it’s running
  if ! ps -p "$dns_pid" >/dev/null 2>&1; then
    echo "Failed to start DNS server on port $port"
    return 1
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

concurent_queries_test() {
  local name="CONCURRENT_QUERIES"
  local domains=(
    "example.com"
    "google.com"
    "seznam.cz"
  )
  local pids=()
  local failures=0

  run_dns_program "$UPSTREAM" "$FILE"

  # Run each query in the background
  for domain in "${domains[@]}"; do
    (
      local status=""
      status=$(get_status "$domain" "$SERVER" "")
      # exit success/fail based on comparison
      [[ "$status" == "NOERROR" ]] && exit 0 || exit 1
    ) &
    pids+=($!)
  done

  # Wait for all background jobs
  for pid in "${pids[@]}"; do
    wait "$pid"
    rc=$?
    if (( rc != 0 )); then
      failures=$((failures + 1))
    fi
  done

  if ((failures > 0)); then
    print_result "$name" "domains" "ERROR" "NOERROR"
  else
    print_result "$name" "domains" "NOERROR" "NOERROR"
  fi

  stop_dns_program $DNS_PID
}

large_domains_log_test() {
  local name="LARGE_DOMAINS_LOG"
  local domain="google.com"
  local expected="NOERROR"

  run_dns_program "$UPSTREAM" "large.log"

  status=$(get_status "$domain" "$SERVER" "")

  print_result "$name" "$domain" "$status" "$expected"

  stop_dns_program $DNS_PID
}

memory_leaks_test() {
  local name="MEMORY_LEAKS"
  local domain="google.com"
  local valgrind_cmd="valgrind --leak-check=full"

  run_dns_program "$UPSTREAM" "$FILE" "$valgrind_cmd"

  stop_dns_program $DNS_PID

  if grep -q "definitely lost: 0 bytes in 0 blocks" "dns$((total + 1)).out" && \
     grep -q "indirectly lost: 0 bytes in 0 blocks" "dns$((total + 1)).out"; then
    print_result "$name" "$domain" "NO_LEAKS" "NO_LEAKS"
  else
    print_result "$name" "$domain" "LEAKS_FOUND" "NO_LEAKS"
  fi
}

## Test resolver
echo -e "${BLUE}[*] Testing resolver functionality${RESET}"
for test in "${RESOLVER_TESTS[@]}"; do
  IFS=',' read -r name server upstream domain options expected <<< "$test"

  run_dns_program "$upstream" "$FILE"

  status=$(get_status "$domain" "$server" "$options")
  print_result "$name" "$domain" "$status" "$expected"

  stop_dns_program "$DNS_PID"
done

concurent_queries_test

large_domains_log_test

memory_leaks_test

echo

### Summary
echo "------------------------------------------------------------"
echo -e "${GREEN}Passed:${RESET} $pass"
echo -e "${RED}Failed:${RESET} $fail"
echo "------------------------------------------------------------"
echo -e "Total Tests: ${BLUE}$total${RESET}"
echo "------------------------------------------------------------"
