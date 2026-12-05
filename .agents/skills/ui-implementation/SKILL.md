---
name: ui-implementation
description: Build or change user-facing UI (pages, components, forms, layouts, styling) so it matches the project's design system and is accessible. Use for any frontend visual or interaction work, including implementing a design or mockup.
---

# UI implementation

The design rules live in `docs/design-system.md`. Read it before starting. This skill is the procedure; that file is the source of truth for tokens and components.

## 1. Before writing code

1. Read `docs/design-system.md`.
2. Check the existing component inventory (the folder named in AGENTS.md / the design system). **Reuse or extend an existing component before creating a new one.**
3. Find a similar existing screen and follow its layout, spacing and state-handling patterns.
4. If given a mockup or description, list the states you'll need before coding: loading, empty, error, success, disabled, and long-content/overflow.

## 2. Build

- **Tokens only:** colours, spacing, radii, shadows, font sizes and breakpoints come from the design tokens. No raw hex values, no magic pixel numbers. If a value isn't in the tokens, ask rather than inventing one.
- **Semantic HTML first:** `button` for actions, `a` for navigation, real `label` elements for inputs, headings in order, landmarks (`main`, `nav`, `header`).
- **Every state handled:** loading (skeleton or spinner), empty (with a next action), error (what happened and how to recover), success feedback.
- **Responsive:** build mobile-first, then check each breakpoint in the design system. No horizontal scrolling at 320px wide.
- **Copy:** follow the voice and tone rules. Use sentence case for buttons and headings, and make error messages say what to do next.
- New components need a short usage example or story if the project has Storybook or similar, plus a component test (see the `write-tests` skill).

## 3. Accessibility checklist (WCAG 2.2 AA)

- [ ] Everything works with the keyboard alone, in a logical tab order, with a visible focus indicator
- [ ] Every interactive element has an accessible name (visible label, `aria-label` only when there's no visible text)
- [ ] Text contrast is at least 4.5:1 (3:1 for large text and UI components); information isn't conveyed by colour alone
- [ ] Form errors are tied to their fields (`aria-describedby`) and announced
- [ ] Images have meaningful `alt` text, or `alt=""` if decorative
- [ ] Touch targets are at least 24×24px
- [ ] Respects `prefers-reduced-motion`
- [ ] Dialogs trap focus and return it on close; Escape closes them

## 4. Verify

- Run the component tests, typecheck and lint.
- If you can view the page (browser tool, screenshot or dev server), check it at the smallest and largest breakpoints and in each state. Compare against the mockup if there is one.
- Put before/after screenshots in the PR under "Screenshots".

## Rules

- Don't add a UI library, icon set or font without asking.
- Don't change shared components' existing behaviour without checking where they're used (`rg "<ComponentName"`).
- If the design system and a mockup disagree, follow the design system and flag the difference.
