# Design system

Source of truth for dashboard UI decisions. Tokens are defined in `platform/src/shiftnote/web/static/tokens.css`; this file describes them.

## Principles

1. One screen, one job: a supervisor reads tonight's note; an engineer sees which clock is running out.
2. Accessible by default: WCAG 2.2 AA minimum.
3. Status is never colour alone: always text or an icon as well.

## Colour

| Token | Value | Use |
|---|---|---|
| `--color-primary` | `#1F4FD1` | Primary actions, links, focus ring |
| `--color-primary-hover` | `#183FA8` | Hover/pressed |
| `--color-surface` | `#FFFFFF` | Page and card backgrounds |
| `--color-surface-muted` | `#F5F6F8` | Table stripes, secondary panels |
| `--color-text` | `#14161A` | Body text |
| `--color-text-muted` | `#5B6170` | Secondary text |
| `--color-border` | `#D9DCE3` | Dividers, inputs |
| `--color-success` | `#1E7B34` | Not affected, approved |
| `--color-warning` | `#8A5A00` | Under investigation, clock < 25% left |
| `--color-danger` | `#B3261E` | Affected + exploited, overdue |

Check every pair for 4.5:1 contrast in M5-06 and adjust here if any fail. Dark mode: no (portfolio scope).

## Typography

`system-ui, -apple-system, "Segoe UI", sans-serif`; monospace for ids, hashes and versions. Base 16px, never below 14px.

## Spacing and layout

4px scale: 4, 8, 12, 16, 24, 32, 48. Breakpoints: 640, 1024px. Max content width 1200px.

## Components

Table (sortable, sticky header), status badge (icon + text), countdown (absolute UTC time + relative time), card, button (primary/secondary), form field with error text, dialog, toast. Reuse before creating.

## Voice

Plain and specific. Sentence case. Errors say what to do next. Regulatory terms are used exactly as in the regulation, with a link the first time on each page.
