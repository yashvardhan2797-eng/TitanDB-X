# ADR-0002

## Title

Centralized Version Management

## Status

Accepted

## Context

Version information was initially hardcoded inside the application.

## Decision

Introduce a dedicated Version class within TitanCore to provide a single source of truth for version information.

## Consequences

- Easier maintenance
- Reusable across Titan Labs
- Supports future automatic version generation