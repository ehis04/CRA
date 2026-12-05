"""Smoke tests for the shiftnote package."""

import shiftnote


def test_package_exports_version() -> None:
    assert shiftnote.__version__ == "0.1.0"
