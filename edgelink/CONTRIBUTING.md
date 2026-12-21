# Contributing to EdgeLink

## Development Workflow

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/my-feature`)
3. Make your changes following the coding standards
4. Run tests and static analysis
5. Submit a pull request

## Coding Standards

### C Code (Firmware, Driver, Daemon)
- Use fixed-width integer types (`uint32_t`, `int16_t`, etc.)
- Follow Linux kernel coding style for kernel driver
- Use `const` for immutable data
- Use `static` for file-local functions and variables
- Document function contracts in headers
- No compiler-dependent struct layout for wire protocols

### Python Code (Tests, HIL Framework)
- Follow PEP 8
- Use type hints where practical
- Write tests for new functionality

### Documentation
- Update relevant `.md` files in `docs/` with changes
- Record architectural decisions in `docs/decisions/ADR-XXX.md`

## Commit Guidelines

- Small, focused commits
- Commit tests with the feature they validate
- Use conventional commit messages: `type(scope): description`
  - Types: `feat`, `fix`, `docs`, `refactor`, `test`, `chore`
- Reference issues when applicable

## Testing

All new code must include appropriate tests:
- Unit tests for firmware logic (host-runnable)
- Protocol encode/decode tests (C and Python)
- Kernel logic tests (KUnit or portable)
- HIL tests for hardware integration

Run tests before submitting:
```bash
./scripts/run_unit_tests.sh
```

## Hardware Testing

Physical hardware tests require the STM32 Nucleo and Raspberry Pi 4 setup. Document test configuration and results in PR.

## Questions

Open an issue for design questions or clarification before starting significant work.