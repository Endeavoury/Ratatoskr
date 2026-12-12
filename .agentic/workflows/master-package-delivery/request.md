# Master package delivery

The maintainer requested CI/CD that deploys a version on pushes to `master`,
including NuGet and npm packages. Continue from the existing package and test
workflows at d9852dd666696ebe05990f4488e81cd34b66c187 and the approved
[previous package pipeline](../github-actions-repair/agents/final-reviewer/final-review/reviews/g14.md).

Each push produces a uniquely versioned GitHub prerelease and tested NuGet,
npm, and PyPI packages. Exact version tags retain stable releases. Existing
Maven, Rust, Ruby, and other source artifacts remain downloadable. Use the
current test workflows as publication gates. Registry enablement requires
maintainer-controlled package identities and trusted publisher settings.
This task configures future publication from GitHub Actions. Local and hosted
verification must avoid a live registry write.

G0 accepts this build and distribution scope. G12 covers package compatibility,
G13 covers the publishing guide, and G14 covers final review of the workflow.
Protocol behavior, tests, native ABI, and package IDs are baseline inputs.
