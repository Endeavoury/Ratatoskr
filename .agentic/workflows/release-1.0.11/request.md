# Release Ratatoskr 1.0.11

The maintainer requested release 1.0.11 and specified Ratatoskr.DNS as the NuGet
replacement for Endeavoury.DNS.Client. Use Ratatoskr.Core for the canonical
NuGet package because Ratatoskr already exists on NuGet.org. The npm package
already uses the Ratatoskr scope. Keep ABI 1, assembly names, namespaces and
binding behavior. Release through master and v1.0.11 after validation. Include
the previously staged Pages catalog template needed by the release documentation.

Baseline c1b900a692cc8cf77d82fa274f05d26cd9ab8209 on master. Preserve unrelated
untracked work. G0 accepts the scope. Validate metadata, package identities,
package consumers, documentation, and publication workflow. Independent G12
and G14 apply. The maintainer authorizes git and release publication for this
version. Registry setup is limited by existing account access.
