#!/usr/bin/env python3
"""Exercise ratos output and UDP-to-TCP fallback with a loopback DNS server."""

import json
import socket
import struct
import subprocess
import sys
import threading


def question_end(packet: bytes) -> int:
    position = 12
    while True:
        length = packet[position]
        position += 1
        if length == 0:
            return position + 4
        position += length


def serve(udp: socket.socket, tcp: socket.socket, nxdomain: bool) -> None:
    query, peer = udp.recvfrom(512)
    end = question_end(query)
    if nxdomain:
        response = query[:2] + b"\x81\x83\x00\x01\x00\x00\x00\x00\x00\x00" + query[12:end]
        udp.sendto(response, peer)
        return

    truncated = query[:2] + b"\x83\x80\x00\x01\x00\x00\x00\x00\x00\x00" + query[12:end]
    udp.sendto(truncated, peer)
    connection, _ = tcp.accept()
    with connection, connection.makefile("rb") as stream:
        connection.settimeout(4)
        size = struct.unpack("!H", stream.read(2))[0]
        request = stream.read(size)
        end = question_end(request)
        answer_record = b"\xc0\x0c\x00\x01\x00\x01\x00\x00\x00\x3c\x00\x04\xc0\x00\x02\x2a"
        additional_record = b"\xc0\x0c\x00\x01\x00\x01\x00\x00\x00\x78\x00\x04\xc0\x00\x02\x2b"
        answer = (request[:2] + b"\x81\x80\x00\x01\x00\x01\x00\x00\x00\x01"
                  + request[12:end] + answer_record + additional_record)
        connection.sendall(struct.pack("!H", len(answer)) + answer)


def run_cli(ratos: str, *arguments: str) -> subprocess.CompletedProcess:
    return subprocess.run([ratos, *arguments], check=False, capture_output=True, text=True, timeout=5)


def run_query(ratos: str, *options: str, name: str = "example.com",
              nxdomain: bool = False) -> subprocess.CompletedProcess:
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as tcp:
        tcp.bind(("127.0.0.1", 0))
        tcp.listen(1)
        tcp.settimeout(4)
        port = tcp.getsockname()[1]
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as udp:
            udp.bind(("127.0.0.1", port))
            udp.settimeout(4)
            worker = threading.Thread(target=serve, args=(udp, tcp, nxdomain), daemon=True)
            worker.start()
            completed = run_cli(ratos, "dns", "a", name, "--server", "127.0.0.1",
                                "--port", str(port), "--timeout", "2000", *options)
            worker.join(timeout=2)
    return completed


def require(condition: bool, message: str, completed: subprocess.CompletedProcess) -> None:
    if not condition:
        raise AssertionError(f"{message}: {completed}")


def main() -> int:
    if len(sys.argv) != 2:
        return 2
    ratos = sys.argv[1]

    plain = run_query(ratos)
    require(plain.returncode == 0 and not plain.stderr and plain.stdout == "192.0.2.42\n",
            "plain output must contain only the answer", plain)

    json_result = run_query(ratos, "--json")
    require(json_result.returncode == 0 and not json_result.stderr, "JSON query failed", json_result)
    require(json.loads(json_result.stdout) == {
        "protocol": "dns",
        "query": {"name": "example.com", "type": "A", "server": "127.0.0.1"},
        "response": {"rcode": "NOERROR", "authoritative": False, "truncated": False, "records": [
            {"type": "A", "typeCode": 1, "name": "example.com", "ttl": 60,
             "section": "answer", "address": "192.0.2.42"},
            {"type": "A", "typeCode": 1, "name": "example.com", "ttl": 120,
             "section": "additional", "address": "192.0.2.43"},
        ]},
    }, "JSON result must match the fallback response", json_result)

    table = run_query(ratos, "--table")
    require(table.returncode == 0 and not table.stderr, "table query failed", table)
    columns = ["SECTION", "TYPE", "TTL", "NAME", "DATA"]
    lines = [line.split(maxsplit=4) for line in table.stdout.splitlines() if line.strip()]
    require(lines.count(columns) == 1, "table must have one record header", table)
    header = lines.index(columns)
    summary = " ".join(" ".join(line) for line in lines[:header])
    require("NOERROR" in summary and "A" in summary.split() and "127.0.0.1" in summary,
            "table must show the query type, resolver, and response code", table)
    rows = [[line[0].lower(), *line[1:]] for line in lines[header + 1:]]
    require(rows == [["answer", "A", "60", "example.com", "192.0.2.42"],
                     ["additional", "A", "120", "example.com", "192.0.2.43"]],
            "table must preserve section, TTL, and result order", table)

    conflict = run_cli(ratos, "dns", "example.com", "--json", "--table")
    require(conflict.returncode == 2 and not conflict.stdout and
            "--json" in conflict.stderr and "--table" in conflict.stderr,
            "conflicting output modes must be reported on stderr", conflict)

    help_result = run_cli(ratos, "dns", "--help")
    require(help_result.returncode == 0 and not help_result.stderr and
            "--table" in help_result.stdout and "Examples" in help_result.stdout,
            "DNS help must show the table option and examples", help_result)
    help_alias = run_cli(ratos, "help", "dns")
    require(help_alias.returncode == 0 and not help_alias.stderr and help_alias.stdout == help_result.stdout,
            "the help alias must render the DNS command help", help_alias)

    type_named_query = run_query(ratos, name="a")
    require(type_named_query.returncode == 0 and not type_named_query.stderr and
            type_named_query.stdout == "192.0.2.42\n",
            "an explicit type must allow a name that equals a type", type_named_query)

    missing = run_query(ratos, nxdomain=True)
    require(missing.returncode == 5 and not missing.stdout and "NXDOMAIN" in missing.stderr,
            "plain NXDOMAIN must report its response code on stderr", missing)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
