#!/usr/bin/env bash
# DNS Trie Test Suite Script
# Usage: ./test.sh [DNS_IP] [DNS_PORT]
# Example: ./test.sh 127.0.0.1 54321

SERVER=${1:-127.0.0.1}
PORT=${2:-54321}

# Colors
GREEN="\e[32m"
RED="\e[31m"
YELLOW="\e[33m"
BLUE="\e[34m"
CYAN="\e[36m"
RESET="\e[0m"

# Blocked domains tests cases
BLOCKED_TESTS=(
  "cn"
  "cn."
  "1cn"
  "hidden-cn"
  "satelit.ru"
  "news.satelit.ru"
  "foo.satelit.ru"
  "propaganda.ru"
  "deep.news.satelit.ru"
  "NEWS.SATELIT.ru"
)

# Allowed domains test cases
ALLOWED_TESTS=(
  "hidden-cn.example.com"
  "www.web.com"
  "web.com"
  "example.com"
  "other.ru"
)

# Invalid domains test cases
INVALID_TESTS=(
  ".example.com"
  "example..com"
  "-example.com"
  "example-.com"
  "exa_mple.com"
)

echo -e "${CYAN}DNS Trie Test Suite${RESET}"
echo -e "Testing via server: ${YELLOW}${SERVER}:${PORT}${RESET}"
echo "------------------------------------------------------------"
echo

# Counters
total=0
pass=0
fail=0
invalid_count=0

# Add trailling dot to domain if not present
add_dot() {
    local input="$1"
    if [[ "$input" != *"." ]]; then
        input="${input}."
    fi
    echo "$input"
}

### Helper to print results
print_result() {
  local status="$1"
  local domain="$2"
  local expected="$3"

  if [[ "$expected" == "BLOCKED" && ( "$status" == "BLOCKED" ) ]]; then
    echo -e "${GREEN}PASS${RESET}\t$domain → BLOCKED"
    pass=$((pass + 1))
  elif [[ "$expected" == "BLOCKED" && "$status" == "ALLOWED" ]]; then
    echo -e "${RED}FAIL${RESET}\t$domain → Unexpectedly ALLOWED"
    fail=$((fail + 1))

  elif [[ "$expected" == "ALLOWED" && ( "$status" == "ALLOWED" ) ]]; then
    echo -e "${GREEN}PASS${RESET}\t$domain → ALLOWED"
    pass=$((pass + 1))
  elif [[ "$expected" == "ALLOWED" && "$status" == "BLOCKED" ]]; then
    echo -e "${RED}FAIL${RESET}\t$domain → Unexpectedly BLOCKED"
    fail=$((fail + 1))

  elif [[ "$expected" == "INVALID" && ( "$status" == "INVALID" ) ]]; then
    echo -e "${GREEN}PASS${RESET}\t$domain → INVALID"
    pass=$((pass + 1))
  elif [[ "$expected" == "INVALID" && "$status" == "VALID" ]]; then
    echo -e "${RED}FAIL${RESET}\t$domain → Unexpectedly VALID"
    fail=$((fail + 1))
  else
    echo -e "${YELLOW}WARN${RESET}\t$domain → Status=$status (check)"
    no_response=$((no_response + 1))
  fi

  total=$((total + 1))
}

### Test blocked domains
echo -e "${BLUE}[*] Testing domains expected to be BLOCKED${RESET}"
for domain in "${BLOCKED_TESTS[@]}"; do
  dig @"$SERVER" -p "$PORT" "$domain" A +noall +comments > /dev/null 2>&1
  d=$(add_dot $domain)
  if grep -q "Domain name $d filtered" "dns.out"; then
    status="BLOCKED"
    print_result "$status" "$d" "BLOCKED"
  else
    status="ALLOWED"
    print_result "$status" "$d" "BLOCKED"
  fi
done
echo

### Test allowed domains
echo -e "${BLUE}[*] Testing domains expected to be ALLOWED${RESET}"
for domain in "${ALLOWED_TESTS[@]}"; do
  dig @"$SERVER" -p "$PORT" "$domain" A +noall +comments > /dev/null 2>&1
  d=$(add_dot $domain)
  if ! grep -q "Domain name $d filtered" "dns.out"; then
    status="ALLOWED"
    print_result "$status" "$d" "ALLOWED"
  else
    status="BLOCKED"
    print_result "$status" "$d" "ALLOWED"
  fi
done
echo

### Test invalid domains
echo -e "${BLUE}[*] Testing domains expected to be INVALID${RESET}"
for domain in "${INVALID_TESTS[@]}"; do
  d=$(add_dot $domain)
  if grep -q "Invalid format in domain name $d" "dns.out"; then
    status="INVALID"
    print_result "$status" "$d" "INVALID"
  else
    status="VALID"
    print_result "$status" "$d" "INVALID"
  fi
done
echo

### Summary
echo "------------------------------------------------------------"
echo -e "${GREEN}Passed:${RESET} $pass"
echo -e "${RED}Failed:${RESET} $fail"
echo "------------------------------------------------------------"
echo -e "Total Tests: ${BLUE}$total${RESET}"
echo "------------------------------------------------------------"
