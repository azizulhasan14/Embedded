# Test Framework

## Structure

```
tests/
├── unit/               # Host-runnable unit tests
│   ├── firmware/       # Firmware logic tests (C + Unity)
│   ├── protocol/       # Protocol encode/decode tests (C + Python)
│   ├── daemon/         # Daemon logic tests (C)
│   └── python/         # Python test utilities
├── integration/        # Integration tests (require built artifacts)
│   ├── driver/         # Driver + userspace integration
│   └── daemon/         # Daemon + network integration
├── hil/                # Hardware-in-the-loop tests (require physical hardware)
│   ├── test_boot_and_probe.py
│   ├── test_protocol.py
│   ├── test_telemetry.py
│   ├── test_commands.py
│   ├── test_driver_recovery.py
│   ├── test_sensor_faults.py
│   ├── test_stress.py
│   └── test_soak.py
├── fault_injection/    # Fault injection tests
│   ├── corrupt_frames.py
│   ├── sensor_failure.py
│   └── mcu_reset.py
├── soak/               # Long-duration reliability tests
│   └── soak_test.py
├── fixtures/           # Test fixtures and helpers
│   ├── conftest.py
│   ├── platform.py
│   ├── device_control.py
│   └── log_collection.py
└── README.md
```

## Running Tests

### Unit Tests (no hardware required)

```bash
# C unit tests (firmware, protocol, daemon)
./scripts/run_unit_tests.sh

# Python unit tests
pytest tests/unit/python/ -v
```

### Integration Tests (require built driver/daemon, no hardware)

```bash
pytest tests/integration/ -v
```

### HIL Tests (require STM32 + Raspberry Pi hardware)

```bash
# Smoke test
pytest tests/hil/test_boot_and_probe.py -v

# Full suite
./scripts/run_hil.sh
```

### Fault Injection Tests

```bash
pytest tests/fault_injection/ -v
```

### Soak Tests

```bash
# Long-running test (configure duration in test)
pytest tests/soak/ -v --timeout=3600
```

## Test Configuration

Create `tests/config.yaml` for hardware-specific settings:

```yaml
platform:
  pi_host: "raspberrypi.local"
  pi_user: "pi"
  firmware_path: "/path/to/firmware.bin"
  device_tree_overlay: "edgelink-mcu"
  
timeouts:
  spi_transfer_ms: 100
  daemon_start_s: 5
  mcu_reset_s: 3
```

## Reports

Tests generate:
- JUnit XML: `test-results/junit.xml`
- JSON summary: `test-results/summary.json`
- Logs: `test-results/logs/`