#!/usr/bin/env bash
set -euo pipefail

output=${1:-}
if [[ $# != 1 || ! "$output" =~ ^build/[A-Za-z0-9][A-Za-z0-9._-]*$ ]]; then
  echo "Usage from the repository root: bash docs/site/prepare.sh build/<site-source>" >&2
  exit 2
fi
if [[ -L build || -L "$output" ]]; then
  echo "Use a regular directory for $output." >&2
  exit 2
fi

mkdir -p "$output"
if [[ -n "$(ls -A "$output")" ]]; then
  echo "The site source directory must be empty: $output" >&2
  exit 2
fi

site=docs/site
cp -R "$site"/{_config.yml,_data,_layouts,assets,index.html,implementation,protocols,languages,package-catalog} "$output/"

repository=https://github.com/Endeavoury/Ratatoskr/blob/master
for source in docs/*.md bindings/README.md bindings/*/README.md; do
  mkdir -p "$output/${source%/*}"
  title=$(awk '/^# / { print substr($0, 3); exit }' "$source" | sed "s/'/''/g")
  {
    printf '%s\n' '---' 'layout: article' "title: '$title'" "source_path: '$source'" '---'
    # Keep links to repository-only files on GitHub in the staged copies.
    sed -e "s|](agentic/|]($repository/docs/agentic/|g" \
      -e "s|](man/|]($repository/docs/man/|g" \
      -e "s|](\.\./\.github/|]($repository/.github/|g" "$source"
  } > "$output/$source"
done
