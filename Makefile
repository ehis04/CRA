.PHONY: setup firmware certs test lint typecheck sbom serve sim ci

UV ?= $(shell command -v uv 2>/dev/null || echo $(HOME)/.local/bin/uv)

setup:
	bash scripts/setup-agent-kit.sh
	$(UV) sync --directory platform

firmware:
	cmake -B firmware/build -S firmware -DPICO_BOARD=pico2_w -DPICO_SDK_PATH=$(CURDIR)/firmware/extern/pico-sdk -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build firmware/build -j$$(nproc)

certs:
	bash scripts/gen-certs.sh

test:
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
	@echo "Device simulator will be wired in M1-05."

ci: lint typecheck test
