#!/bin/bash
# Run all unit tests (host-runnable, no hardware required)

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"

echo "Running unit tests..."
echo "Repository: $REPO_ROOT"

# Track overall status
FAILED=0

# 1. Protocol C unit tests
echo ""
echo "=== Protocol C Unit Tests ==="
if [[ -f "$REPO_ROOT/protocol/build/Makefile" ]] || [[ -f "$REPO_ROOT/protocol/CMakeLists.txt" ]]; then
    cd "$REPO_ROOT/protocol"
    if [[ -f "CMakeLists.txt" ]]; then
        mkdir -p build && cd build
        cmake -DBUILD_TESTS=ON ..
        make -j$(nproc)
        if [[ -f "test_protocol" ]]; then
            ./test_protocol
        else
            echo "WARNING: test_protocol binary not found"
        fi
    fi
else
    echo "SKIP: Protocol C tests not configured"
fi

# 2. Protocol Python tests
echo ""
echo "=== Protocol Python Tests ==="
cd "$REPO_ROOT"
if command -v pytest &> /dev/null; then
    pytest tests/unit/protocol/ -v --tb=short || FAILED=1
else
    echo "SKIP: pytest not installed (pip install -r requirements.txt)"
fi

# 3. Firmware host unit tests
echo ""
echo "=== Firmware Host Unit Tests ==="
if [[ -f "$REPO_ROOT/firmware/stm32/Tests/unit/Makefile" ]] || [[ -f "$REPO_ROOT/firmware/stm32/Tests/unit/CMakeLists.txt" ]]; then
    cd "$REPO_ROOT/firmware/stm32/Tests/unit"
    if [[ -f "CMakeLists.txt" ]]; then
        mkdir -p build && cd build
        cmake ..
        make -j$(nproc)
        if [[ -f "test_firmware" ]]; then
            ./test_firmware
        else
            echo "WARNING: test_firmware binary not found"
        fi
    fi
else
    echo "SKIP: Firmware host tests not configured"
fi

# 4. Daemon unit tests
echo ""
echo "=== Daemon Unit Tests ==="
if [[ -f "$REPO_ROOT/userspace/daemon/tests/CMakeLists.txt" ]]; then
    cd "$REPO_ROOT/userspace/daemon/tests"
    mkdir -p build && cd build
    cmake ..
    make -j$(nproc)
    if [[ -f "test_daemon" ]]; then
        ./test_daemon
    else
        echo "WARNING: test_daemon binary not found"
    fi
else
    echo "SKIP: Daemon tests not configured"
fi

# 5. Python test framework unit tests
echo ""
echo "=== Python Test Framework Unit Tests ==="
cd "$REPO_ROOT"
if command -v pytest &> /dev/null; then
    rc=0
    pytest tests/unit/python/ -v --tb=short || rc=$?
    # pytest exit code 5 = no tests collected in this directory
    if [[ $rc -ne 0 && $rc -ne 5 ]]; then FAILED=1; fi
else
    echo "SKIP: pytest not installed"
fi

echo ""
if [[ $FAILED -eq 0 ]]; then
    echo "=== All unit tests PASSED ==="
    exit 0
else
    echo "=== Some unit tests FAILED ==="
    exit 1
fi