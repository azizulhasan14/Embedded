# CI Pipeline

## GitHub Actions Workflow

The CI pipeline runs on GitHub-hosted runners for host-testable code and can be extended to self-hosted runners for hardware tests.

### Stages

1. **format_and_lint** - Code formatting and static analysis
2. **protocol_unit_tests** - Protocol library tests (C + Python)
3. **firmware_host_tests** - Firmware logic unit tests (host-compiled)
4. **userspace_tests** - Daemon unit tests
5. **kernel_driver_build** - Kernel driver build against pinned kernel headers
6. **python_hil_framework_tests** - Python test framework unit tests
7. **hardware_smoke** - (Self-hosted) Physical hardware smoke test
8. **report_and_archive** - Collect and publish test artifacts

### Running Locally

```bash
# Install act for local GitHub Actions testing
# https://github.com/nektos/act
act -j format_and_lint
act -j protocol_unit_tests
```

### Self-Hosted Runner for Hardware Tests

Configure a self-hosted runner on the Raspberry Pi bench:

1. Go to Repository Settings → Actions → Runners
2. Add self-hosted runner on the Pi
3. Label it `self-hosted`, `linux`, `arm64`, `edgelink-hil`
4. The `hardware_smoke` job will run on this runner

### Required Secrets

For hardware test runner:
- `PI_HOST` - Raspberry Pi hostname/IP
- `PI_USER` - SSH username
- `PI_SSH_KEY` - Private key for SSH access

### Artifacts

Each workflow run publishes:
- JUnit XML test results
- JSON test summaries
- Build artifacts (firmware .bin, driver .ko, daemon binary)
- Logs from hardware tests