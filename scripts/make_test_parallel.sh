#!/bin/bash
# Run verifying tests in parallel using all available cores
make test TFLAGS="-j$(nproc)"
