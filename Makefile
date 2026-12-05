.PHONY: setup firmware test lint typecheck sbom serve sim ci

setup:
	bash scripts/setup-agent-kit.sh
	uv sync --directory platform

firmware:
	@echo "Firmware build will be wired in M1-01."

test:
	uv run --directory platform pytest

lint:
	uv run --directory platform ruff check src tests

typecheck:
	uv run --directory platform mypy src

sbom:
	@echo "SBOM generation will be wired in M2."

serve:
	@echo "Dashboard server will be wired in M5/M8."

sim:
	@echo "Device simulator will be wired in M1-05."

ci: lint typecheck test
