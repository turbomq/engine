# Releasing

TurboMQ publishes with `uv`, PEP 517 builds, and PyPI trusted publishing.

## Prerequisites

- Configure PyPI trusted publishing for the `pypi` environment.
- Configure TestPyPI trusted publishing for the `testpypi` environment.
- Keep the release version in `pyproject.toml`.

## Local checks

```bash
uv lock
uv sync --locked --dev
uv run python setup.py build_ext --inplace
uv run python -m build
uv run twine check dist/*
```

## TestPyPI release

Run the `Publish` workflow manually and select `testpypi`.

## PyPI release

1. Update `version` in `pyproject.toml`.
2. Run the local checks.
3. Commit the release change.
4. Create and push a matching tag:

```bash
git tag v0.1.10
git push origin v0.1.10
```

The `Publish` workflow builds the distributions and publishes them to PyPI when a `v*` tag is pushed.
