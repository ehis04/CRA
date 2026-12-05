# Platform (platform/)

Applies to everything under `platform/`. The root AGENTS.md still applies; this file adds Python and dashboard specifics.

## Commands (run from repo root)

| Task | Command |
|---|---|
| Dev server | `make serve` (http://localhost:8000) |
| Simulator | `make sim` |
| Test one file | `uv run pytest platform/tests/unit/test_x.py -q` |
| New migration | `uv run alembic revision --autogenerate -m "<msg>"`, then review by hand |
| Apply migrations | `uv run alembic upgrade head` |
| Refresh fixtures | `uv run shiftnote feeds record-fixtures` (network; never in tests) |

## Layering

`web/routes` → services (`sbom`, `feeds`, `match`, `triage`, `cra`, `notes`, `telemetry`) → `store` (repositories). Only repositories touch the DB. No upward imports.

## Conventions

- Pydantic models at boundaries; never return ORM objects from routes.
- All HTTP goes through `feeds.cache.Client` (rate limits, generic User-Agent, cache). Tests run with the network blocked.
- `cra/` has no outbound network code at all; a test enforces it.
- All times are timezone-aware UTC internally; convert only for display.
- Triage rules (`triage/rules/*.yaml`) must cite a source link; unknown → `under_investigation`.
- Shift notes: the model writer sees only facts JSON; the checker must pass or the template note is used.
- Dashboard: Jinja2 + htmx, design tokens only (`docs/design-system.md`), `ui-implementation` skill for all UI work.
- Log identifiers, never secrets or personal data.
