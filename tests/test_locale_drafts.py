#!/usr/bin/env python3
"""Regression coverage for stable source-key validation in saved draft batches."""

from __future__ import annotations

import hashlib
import importlib.util
import json
from pathlib import Path
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts" / "check_locale_drafts.py"
sys.path.insert(0, str(SCRIPT.parent))


def write_json(path: Path, value: object) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, ensure_ascii=False) + "\n", encoding="utf-8")


def digest(value: str) -> str:
    return hashlib.sha256(value.encode("utf-8")).hexdigest()


def main() -> None:
    spec = importlib.util.spec_from_file_location("check_locale_drafts", SCRIPT)
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)

    original = {f"Key{index:02d}": f"Source {index}" for index in range(40)}
    input_rows = [{"key": key, "source": value} for key, value in original.items()]
    entries = [{"key": key, "translation": f"Translation {index}"}
               for index, key in enumerate(original)]
    batch = {"locale": "de-DE", "input": input_rows, "entries": entries}
    verdicts = [{
        "locale": "de-DE", "key": row["key"], "verdict": "accept",
        "sourceSha256": digest(original[row["key"]]),
        "translationSha256": digest(row["translation"]),
    } for row in entries]

    with tempfile.TemporaryDirectory(prefix="copperfin-locale-drafts-") as temporary:
        draft_root = Path(temporary)
        write_json(draft_root / "de-DE-000.json", batch)
        write_json(draft_root / "copperfin-de-review-000.json", {"entries": verdicts})
        readme = "# Synthetic draft\n\n| Locale | First-pass strings | Independently accepted | Needs revision |\n| --- | ---: | ---: | ---: |\n| `de-DE` | 40 of 40 | 40 | 0 |\n"
        (draft_root / "README.md").write_text(readme, encoding="utf-8")

        module.validate_directory(draft_root, original)

        grown_source = dict(original)
        grown_source = {**{key: value for key, value in list(grown_source.items())[:10]},
                        "NewlyInsertedKey": "Inserted source text",
                        **{key: value for key, value in list(grown_source.items())[10:]}}
        (draft_root / "README.md").write_text(readme.replace("40 of 40", "40 of 41"),
                                                encoding="utf-8")
        module.validate_directory(draft_root, grown_source)

        grown_source["Key10"] = "Changed source text"
        try:
            module.validate_directory(draft_root, grown_source)
        except ValueError as error:
            assert "Source key or text mismatch" in str(error), error
        else:
            raise AssertionError("changed source text was accepted for a saved draft key")

    print("locale draft stable-key checks: PASS")


if __name__ == "__main__":
    main()
