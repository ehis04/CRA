.PHONY: setup firmware certs test-firmware test lint typecheck sbom serve sim ci

UV ?= $(shell command -v uv 2>/dev/null || echo $(HOME)/.local/bin/uv)

setup:
	bash scripts/setup-agent-kit.sh
	$(UV) sync --directory platform

firmware:
	cmake -B firmware/build -S firmware -DPICO_BOARD=pico2_w -DPICO_SDK_PATH=$(CURDIR)/firmware/extern/pico-sdk -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build firmware/build -j$$(nproc)

certs:
	bash scripts/gen-certs.sh

test-firmware:
	@if command -v cmake >/dev/null 2>&1 && command -v ctest >/dev/null 2>&1; then \
		cmake -B firmware/build-host -S firmware/tests && \
		cmake --build firmware/build-host && \
		ctest --test-dir firmware/build-host --output-on-failure; \
	else \
		mkdir -p firmware/build-host && \
		gcc -std=c11 -Wall -Wextra -Werror -Ifirmware/include -Ifirmware/tests/unity firmware/tests/unity/unity.c firmware/src/shiftnote_msg.c firmware/tests/test_msg.c -o firmware/build-host/test_msg && \
		gcc -std=c11 -Wall -Wextra -Werror -Ifirmware/include -Ifirmware/tests/unity firmware/tests/unity/unity.c firmware/src/shiftnote_ringbuf.c firmware/tests/test_ringbuf.c -o firmware/build-host/test_ringbuf && \
		./firmware/build-host/test_msg && \
		./firmware/build-host/test_ringbuf; \
	fi

test: test-firmware
	$(UV) run --directory platform pytest

lint:
	$(UV) run --directory platform ruff check src tests

typecheck:
	$(UV) run --directory platform mypy src

sbom:
	@echo "SBOM generation will be wired in M2."

serve:
	@echo "Dashboard server will be wired in M5/M8."

sim:
	$(UV) run --directory platform python -m shiftnote.sim --count 3 --dry-run

ci: lint typecheck test
