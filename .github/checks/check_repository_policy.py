#!/usr/bin/env python3
"""Limited first-party documentation policy; not a complete documentation audit."""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path


LINK_RE = re.compile(r"(?<!!)\[[^]]*\]\(([^)\s]+)(?:\s+[^)]*)?\)")
DRIVE_RE = re.compile(r"(?<![A-Za-z])[A-Za-z]:[\\/]")
UNC_RE = re.compile(r"(?<!\S)\\\\[^\\/]+[\\/]")
PROVENANCE_RE = re.compile(r"\b(?:ChatGPT|Codex|GPT-[0-9]|Claude|Gemini)\b", re.IGNORECASE)


def load_config(path: Path) -> dict:
    data = json.loads(path.read_text(encoding="utf-8"))
    if not isinstance(data.get("bilingual_pairs"), list):
        raise ValueError("bilingual_pairs must be a list")
    return data


def under_prefix(path: Path, prefix: str) -> bool:
    return prefix == "." or path.as_posix() == prefix or path.as_posix().startswith(prefix.rstrip("/") + "/")


def first_party_markdown(repo: Path, config: dict) -> list[Path]:
    roots = config.get("first_party_roots", ["."])
    excluded = config.get("exclude_prefixes", [])
    return [path for path in repo.rglob("*.md")
            if not {".git", ".ci-template", "managed_components", "build", "gen_bmgr_codes"}.intersection(path.relative_to(repo).parts)
            and not any(under_prefix(path.relative_to(repo), prefix) for prefix in excluded)
            and any(under_prefix(path.relative_to(repo), prefix) for prefix in roots)]


def relative_targets(text: str) -> list[str]:
    targets = []
    links = LINK_RE.findall(text)
    links.extend(re.findall(r'<(?:a|img)\s+(?:href|src)="([^"]+)"', text, re.I))
    for target in links:
        target = target.split("#", 1)[0].strip("<>")
        if target and not re.match(r"(?:[a-z]+:|#|/)", target, re.I):
            targets.append(target)
    return targets


def links_to(source: Path, target: Path) -> bool:
    return any((source.parent / link).resolve() == target.resolve()
               for link in relative_targets(source.read_text(encoding="utf-8")))


def check(repo: Path, config: dict) -> list[str]:
    findings: list[str] = []
    for pair in config["bilingual_pairs"]:
        english, chinese = repo / pair["english"], repo / pair["chinese"]
        if not english.is_file() or not chinese.is_file():
            findings.append(f"BILINGUAL_PAIR_MISSING: {pair['english']} <-> {pair['chinese']}")
            continue
        if not links_to(english, chinese):
            findings.append(f"BILINGUAL_LINK_MISSING: {pair['english']} -> {pair['chinese']}")
        if not links_to(chinese, english):
            findings.append(f"BILINGUAL_LINK_MISSING: {pair['chinese']} -> {pair['english']}")
    for path in first_party_markdown(repo, config):
        text = path.read_text(encoding="utf-8")
        relative = path.relative_to(repo).as_posix()
        if DRIVE_RE.search(text) or UNC_RE.search(text):
            findings.append(f"LOCAL_PATH: {relative}")
        if PROVENANCE_RE.search(text):
            findings.append(f"TOOL_OR_MODEL_PROVENANCE: {relative}")
        for target in relative_targets(text):
            candidate = (path.parent / target).resolve()
            try:
                candidate.relative_to(repo.resolve())
            except ValueError:
                findings.append(f"RELATIVE_LINK_ESCAPES_REPOSITORY: {relative} -> {target}")
                continue
            if not candidate.exists():
                findings.append(f"RELATIVE_LINK_MISSING: {relative} -> {target}")
    return findings


def check_product(repo: Path) -> list[str]:
    # The V1 and V2 sets have different sizes. Check names, then discover
    # documentation pairs from the actual projects rather than a fixed list.
    examples = repo / "examples"
    sketches = sorted((examples / "arduino/examples").glob("*/*.ino"))
    projects = [p.parent for p in (examples / "esp-idf").glob("*/CMakeLists.txt")]
    projects.extend([examples / "factory", examples / "factory/original"])
    findings = []
    if {p.stem.split("_", 1)[0] for p in sketches} != {"V1", "V2"}:
        findings.append("Expected both V1 and V2 Arduino sketches")
    for ino in sketches:
        if ino.stem != ino.parent.name:
            findings.append(f"Sketch name mismatch: {ino.relative_to(repo)}")
        projects.append(ino.parent)

    config = {
        "first_party_roots": [".", ".github", "docs", "firmware", "examples"],
        "exclude_prefixes": [
            "examples/arduino/libraries", "examples/factory/components/brookesia_core",
            "examples/factory/components/XiaozhiApp/third_party/xiaozhi_esp32",
            "examples/esp-idf/90_axp2101_pmu/components/XPowersLib",
        ],
    }
    pairs = {path / "README.md" for path in projects}
    pairs.update(p for p in first_party_markdown(repo, config) if not p.name.endswith("_ZH.md"))
    config["bilingual_pairs"] = [
        {"english": str(p.relative_to(repo)), "chinese": str(p.relative_to(repo).with_stem(p.stem + "_ZH"))}
        for p in sorted(pairs)
    ]
    return findings + check(repo, config)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo", default=".")
    parser.add_argument("--config")
    args = parser.parse_args()
    try:
        repo = Path(args.repo).resolve()
        if args.config:
            findings = check(repo, load_config(Path(args.config)))
        else:
            findings = check_product(repo)
    except (OSError, ValueError, json.JSONDecodeError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2
    for finding in findings:
        print(finding)
    return 1 if findings else 0


if __name__ == "__main__":
    raise SystemExit(main())
