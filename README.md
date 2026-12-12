# Ratatoskr

[![Build and test](https://github.com/Endeavoury/Ratatoskr/actions/workflows/ci.yml/badge.svg)](https://github.com/Endeavoury/Ratatoskr/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/Endeavoury/Ratatoskr?label=release)](https://github.com/Endeavoury/Ratatoskr/releases/latest)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

Ratatoskr is a cross-language networking SDK with one portable C implementation,
many language bindings, and one native command: `ratos`. DNS is the first production
protocol. Future protocols will be added as independent modules without duplicating
their implementations in each language.

> **Milestone status:** the native DNS path, CLI, C ABI, and .NET binding are usable.
> The ABI is version 1, but the product is pre-1.0 and its API should still be treated
> as an initial compatibility contract.

[Implementation documentation](https://endeavoury.github.io/Ratatoskr/) · [Documentation source](docs/README.md)

## Build

Requirements: a C11 compiler and CMake 3.20 or newer.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

On multi-configuration generators, add `--config Release` to build, test, and install.

```sh
cmake --install build --prefix /usr/local
```

For repeatable local builds, equivalent `dev`, `release`, and `sanitize` CMake
presets are included:

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

This installs `ratos`, the shared/static library, public headers, pkg-config metadata,
and CMake target metadata. The native core has no .NET dependency.

## CLI

After building into `build/`, install to your home directory and add its `bin`
directory to your Bash `PATH`.

```bash
cmake --install build --prefix "$HOME/.local"
export PATH="$HOME/.local/bin:$PATH"
ratos dns example.com
```

Add the `export` line to your Bash startup file to keep the path in future sessions.

```sh
ratos help dns
ratos dns example.com
ratos dns a example.com
ratos dns aaaa example.com
ratos dns mx example.com
ratos dns ptr 1.1.1.1
ratos dns ptr 2001:4860:4860::8888
ratos dns example.com --server 1.1.1.1
ratos dns example.com --timeout 3000
ratos dns example.com --table
ratos dns example.com --json
```

In plain mode, stdout contains one answer value per line. Errors and `--verbose`
diagnostics go to stderr, so `IP="$(ratos dns a example.com | head -1)"` captures
the first answer. Use `--table` for a query summary and record details or `--json`
for structured output. These flags are mutually exclusive. See
[DNS behavior](docs/dns.md) for output formats, timeouts, and exit codes.

## C API

```c
#include <ratatoskr/ratatoskr.h>

ratos_context *ctx = ratos_context_create();
ratos_dns_query_options options;
ratos_dns_query_options_init(&options);
options.type = RATOS_DNS_A;
options.server = "1.1.1.1";

ratos_dns_result *result = NULL;
ratos_error error = ratos_dns_query(ctx, "example.com", &options, &result);
if (error == RATOS_OK) {
    for (size_t i = 0; i < ratos_dns_result_count(result); ++i)
        puts(ratos_dns_record_text(ratos_dns_result_record(result, i)));
}
ratos_dns_result_destroy(result);
ratos_context_destroy(ctx);
```

All returned allocations stay owned by Ratatoskr. See [ABI policy](docs/abi.md).

## .NET

```csharp
using Ratatoskr;

var result = await Dns.QueryAsync("example.com", DnsRecordType.A);
foreach (var record in result.Answers)
    Console.WriteLine(record);
```

The .NET package uses source-generated native interop and `SafeHandle`; it calls
`libratatoskr` directly. The legacy `DNS.Client` namespace remains as a compatibility
adapter for existing consumers. See [migration notes](docs/migration-dotnet.md).

## Java

```java
import io.github.endeavoury.ratatoskr.DnsRecordType;
import io.github.endeavoury.ratatoskr.Ratatoskr;

var result = Ratatoskr.dns().query("example.com", DnsRecordType.A);
result.answers().forEach(record -> System.out.println(record.text()));
```

The Java 22+ package uses the finalized Foreign Function & Memory API and bundles the
same native core for supported release platforms. See the
[Java and Maven guide](bindings/java/README.md).

## Python

```python
import ratatoskr

result = ratatoskr.dns.query("example.com", record_type="A")
for record in result.answers:
    print(record.text)
```

The `ratatoskr-sdk` PyPI distribution is a dependency-free `ctypes` binding with
immutable results, typed errors, synchronous and `asyncio` APIs, and bundled native
libraries for supported release platforms. See the
[Python and PyPI guide](bindings/python/README.md).

## Layout

```text
include/ratatoskr/       stable public C API
src/core/                protocol-independent runtime
src/protocols/<name>/    independently built protocol modules
cli/commands/            thin command adapters and registry
bindings/<language>/     language wrappers, tests, and packaging
tests/                   native unit, ABI, fixture, and integration tests
fuzz/<protocol>/         parser fuzz targets and corpora
cmake/                   reusable build policy and installation modules
packaging/               native operating-system packaging
docs/                    architecture, ABI, protocol, and binding contracts
```

Read the [documentation index](docs/README.md), [architecture](docs/architecture.md),
[repository layout](docs/repository-layout.md),
[binding roadmap](bindings/README.md), [DNS documentation](docs/dns.md), and the
[C ABI contract](docs/abi.md). Contributions should keep the central rule intact:

**One implementation. Many languages. One CLI.**

## Agentic engineering

The [agentic operating manual](docs/agentic/README.md) defines Hermes specialist
roles, protocol and binding workflows, artifact templates, handoffs and review gates.
Project context lives in [AGENTS.md](AGENTS.md); role skills live under
`.hermes/skills/`. Follow [Hermes setup](docs/agentic/HERMES_SETUP.md) to discover and
trust them. The orchestrator starts new protocol work with specification research
and new binding work with native ABI mapping. Repository artifacts preserve state
across sessions; independent review governs each handoff.

Released under the [MIT License](LICENSE).
