# Development standards

- Work on a branch and open a pull request. Do not commit to `main`, force-push or
  merge without the owner's review.
- Keep commits focused. Keep renames separate from content changes.
- A feature is done when it has been run and the evidence is in the pull request.
  State what was not tested.
- Fix a bug together with a test where the logic can be tested.
- Add a dependency only when it is needed, and record its licence.
- Add every asset to `Documentation/ASSET_PROVENANCE.md` in the same pull request.
  CI rejects unlisted asset files.
- Do not add franchise names, characters, places, art, music or voice likenesses.
- Unreal (once started): C++ for core systems, Blueprints for configuration and
  iteration. Store `.uasset`/`.umap` in Git LFS. Never commit engine binaries,
  `Binaries/`, `Intermediate/`, `Saved/` or `DerivedDataCache/`.
