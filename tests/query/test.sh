#!/usr/bin/env bash
# DNS Query Test Suite Script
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

# Valid hex for header and question
HEADER="000101000001000000000000"
QUESTION="0000010001"

# Header test cases
HEADER_TESTS=(
  "TOO_SHORT,0001,FORMERR"
  "VALID,000101000001000000000000${QUESTION},NOERROR"
  "QR_1,000180000001000000000000${QUESTION},FORMERR"
  "OPCODE_6,000160000001000000000000${QUESTION},FORMERR"
  "AA_SET,00014000000100000000000003616263${QUESTION},FORMERR"
  "TC_SET,00012000000100000000000003616263${QUESTION},FORMERR"
  "RCODE_4,000100040001000000000000${QUESTION},FORMERR"
  "RCODE_7,000100070001000000000000${QUESTION},FORMERR"
  "QDCOUNT_0,000101000000000000000000${QUESTION},FORMERR"
  "QDCOUNT_2,000101000002000000000000${QUESTION},NOTIMP"
)

LONG_LABEL=$(printf '3f'; printf '41%.0s' {1..63})
QNAME_OVER_255=$(printf "%s%s%s%s00" "$LONG_LABEL" "$LONG_LABEL" "$LONG_LABEL" "$LONG_LABEL")

# Question test cases
QUESTION_TESTS=(
  "QTYPE_A,${HEADER}0000010001,NOERROR"
  "QTYPE_AAAA,${HEADER}00001C0001,NOTIMP"
  "LABEL_OVER_63B,${HEADER}40$(printf '41%.0s' {1..64})00${QUESTION},FORMERR"
  "QNAME_OVER_255B,${HEADER}${QNAME_OVER_255}${QUESTION},FORMERR"
  "TRUNCATED,${HEADER}03$(perl -e 'print unpack("H*", "abc")')00,FORMERR"
  "NO_QUESTION,${HEADER},FORMERR"
  "NO_QTYPE,${HEADER}0361626300,FORMERR"
  "NO_QCLASS,${HEADER}03616263000001,FORMERR"
  "INVALID_QTYPE,${HEADER}0361626300FFFF0001,FORMERR"
  "INVALID_QCLASS,${HEADER}036162630000019999,FORMERR"
)

#!/usr/bin/env bash
IP="127.0.0.1"
PORT="54321"

# Helper: send hex as UDP packet and dump hexdump of response
send_hex() {
    local hex="$1"
    local label="$2"
    echo "=== $label ==="
    perl -e "print pack('H*', '$hex')" | nc -u -w1 -q1 "$IP" "$PORT" | hexdump -v -e '/1 "%02X"'
    echo -e "\n"
}


echo -e "${CYAN}DNS Query Test Suite${RESET}"
echo -e "Testing via server: ${YELLOW}${SERVER}:${PORT}${RESET}"
echo "------------------------------------------------------------"
echo

# Counters
total=0
pass=0
fail=0

test_packet() {
    local name=$1
    local hex=$2
    local expected=$3

    # Send packet and capture response
    response=$(perl -e "print pack('H*', '$hex')" | nc -u -w1 "$SERVER" "$PORT" | hexdump -v -e '/1 "%02X"' | tr -d ' \n\r')

    if [[ -z "$response" ]]; then
        echo "$name → no response received"
        return
    fi

    # Extract 4th byte (flags byte 3)
    byte3=${response:6:2}

    # Ensure byte3 is valid hex
    if ! [[ $byte3 =~ ^[0-9A-Fa-f]{2}$ ]]; then
        echo "$name → invalid response byte: $byte3"
        return
    fi

    # Convert hex to decimal
    val=$((16#$byte3))

    # Extract RCODE (lower 4 bits)
    rcode=$((val & 0x0F))

    # Map to DNS RCODE names
    case $rcode in
        0) status="NOERROR" ;;
        1) status="FORMERR" ;;
        2) status="SERVFAIL" ;;
        4) status="NOTIMP" ;;
        5) status="REFUSED" ;;
        *) status="RCODE=$rcode" ;;
    esac

    if [[ "$status" == "$expected" ]]; then
      echo -e "${GREEN}PASS${RESET}\t$name → $status"
      pass=$((pass + 1))
    else
      echo -e "${RED}FAIL${RESET}\t$name → Unexpectedly $status"
      fail=$((fail + 1))
    fi

    total=$((total + 1))
}

# Test query header
echo -e "${BLUE}[*] Testing queries for valid header${RESET}"
for test in "${HEADER_TESTS[@]}"; do
    IFS=',' read -r name hex expected <<< "$test"
    test_packet $name $hex $expected
done
echo

# Test query question
echo -e "${BLUE}[*] Testing queries for valid question${RESET}"
for test in "${QUESTION_TESTS[@]}"; do
    IFS=',' read -r name hex expected <<< "$test"
    test_packet $name $hex $expected
done
echo

### Summary
echo "------------------------------------------------------------"
echo -e "${GREEN}Passed:${RESET} $pass"
echo -e "${RED}Failed:${RESET} $fail"
echo "------------------------------------------------------------"
echo -e "Total Tests: ${BLUE}$total${RESET}"
echo "------------------------------------------------------------"
