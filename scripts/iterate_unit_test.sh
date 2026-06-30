#!/bin/bash
# Helper script to iterate on a single unit test
# Usage: ./scripts/iterate_unit_test.sh <testnum>

TESTNUM=$1
if [ -z "$TESTNUM" ]; then
  echo "Usage: $0 <testnum>"
  exit 1
fi

# Ensure we are in the root directory
if [ ! -d "tests/unit" ]; then
  echo "Error: Run this from the curl root directory."
  exit 1
fi

echo "===> Building unit tests..."
# We might need to force a rebuild of units.c if we changed Makefile.inc
# but since it depends on Makefile.inc in the Makefile, 'make' should handle it.
make -C tests/unit units || exit 1

echo "===> Running test $TESTNUM..."
export LD_LIBRARY_PATH="$PWD/lib/.libs:$LD_LIBRARY_PATH"

./tests/unit/units "unit$TESTNUM"
