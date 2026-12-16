## Summary

<!-- Briefly describe what this PR changes and why. -->

## Type of Change

- [ ] Safety Interlocks (`app/src/stove_safety.c`)
- [ ] PID / Dual-Zone Controller (`app/src/stove_pid.c`, `stove_controller.c`)
- [ ] Tests / CMake / CI (`tests/`, `CMakeLists.txt`, `.github/`)
- [ ] Documentation (`README.md`, `SECURITY.md`)

## Verification

- [ ] `cmake -B build -DBUILD_TESTS=ON -DCMAKE_C_FLAGS="-Werror" && cmake --build build && ctest --test-dir build --output-on-failure` passes
- [ ] Thermal / mains safety invariants preserved
