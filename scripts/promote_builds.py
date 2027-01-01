#!/usr/bin/env python3
"""
promote_builds.py
Promotes already-compiled release folders across channels (e.g. alpha -> beta)
without recompiling, merging files into the target folder and relabeling
build-manifest.json metadata.
"""

import argparse
import json
import os
import shutil
import sys
from pathlib import Path
from typing import Any, Dict, List


def merge_directory(src_dir: Path, dst_dir: Path) -> int:
    """
    Recursively moves files from src_dir into dst_dir, preserving any existing
    files already present in dst_dir. Returns the number of files moved.
    """
    moved = 0
    dst_dir.mkdir(parents=True, exist_ok=True)
    for src_item in list(src_dir.iterdir()):
        dst_item = dst_dir / src_item.name
        if src_item.is_dir():
            if not dst_item.exists():
                shutil.move(str(src_item), str(dst_item))
                moved += sum(1 for p in dst_item.rglob("*") if p.is_file())
            else:
                moved += merge_directory(src_item, dst_item)
        else:
            if not dst_item.exists():
                shutil.move(str(src_item), str(dst_item))
                moved += 1
    return moved


def relabel_manifests(
    target_dir: Path,
    from_folder: str,
    to_folder: str,
    to_channel: str,
) -> int:
    """
    Updates channel and output_subpath in every build-manifest.json under target_dir.
    Returns the number of manifests updated.
    """
    old_prefix = f"builds/{from_folder}/"
    new_prefix = f"builds/{to_folder}/"
    updated = 0

    for manifest_path in sorted(target_dir.rglob("build-manifest.json")):
        try:
            with open(manifest_path, "r", encoding="utf-8") as f:
                data = json.load(f)
        except Exception as err:
            print(f"[WARN] Failed to read {manifest_path}: {err}", file=sys.stderr)
            continue

        changed = False
        if data.get("channel") != to_channel:
            data["channel"] = to_channel
            changed = True

        subpath = data.get("output_subpath")
        if isinstance(subpath, str) and subpath.startswith(old_prefix):
            data["output_subpath"] = new_prefix + subpath[len(old_prefix):]
            changed = True

        if changed:
            with open(manifest_path, "w", encoding="utf-8") as f:
                json.dump(data, f, indent=2)
            updated += 1

    return updated


def promote_entry(builds_dir: Path, entry: Dict[str, Any]) -> None:
    from_folder = str(entry["from_folder"]).strip()
    to_folder = str(entry["to_folder"]).strip()
    from_channel = str(entry.get("from_channel", "")).strip()
    to_channel = str(entry["to_channel"]).strip()
    tag = str(entry.get("tag", "")).strip()

    src_dir = builds_dir / from_folder
    dst_dir = builds_dir / to_folder

    if not src_dir.is_dir():
        print(f"[SKIP] Source folder not found: {src_dir}")
        return

    print(f"[PROMOTE] {from_folder} -> {to_folder} (tag={tag}, {from_channel} -> {to_channel})")
    moved_files = merge_directory(src_dir, dst_dir)
    shutil.rmtree(src_dir)
    relabeled = relabel_manifests(dst_dir, from_folder, to_folder, to_channel)
    print(f"[PROMOTE] Moved {moved_files} file(s), removed {from_folder}, relabeled {relabeled} build-manifest.json file(s).")


def parse_promotions(raw: str) -> List[Dict[str, Any]]:
    raw = (raw or "").strip()
    if not raw:
        return []
    data = json.loads(raw)
    if not isinstance(data, list):
        raise ValueError("Expected --promotions to be a JSON list")
    return data


def main() -> None:
    parser = argparse.ArgumentParser(description="Promote existing Meshtastic builds across channels")
    parser.add_argument(
        "--promotions",
        default=os.environ.get("PROMOTIONS", "[]"),
        help="JSON list of promotion objects from resolve_matrix.py",
    )
    parser.add_argument(
        "--builds-dir",
        default="builds",
        help="Path to builds directory (default: builds)",
    )
    args = parser.parse_args()

    repo_root = Path(__file__).resolve().parent.parent
    builds_dir = Path(args.builds_dir)
    if not builds_dir.is_absolute():
        builds_dir = repo_root / builds_dir

    promotions = parse_promotions(args.promotions)
    if not promotions:
        print("No promotions requested.")
        return

    print("=" * 60)
    print("Meshtastic Build Channel Promoter")
    print("=" * 60)
    for entry in promotions:
        promote_entry(builds_dir, entry)
    print("=" * 60)


if __name__ == "__main__":
    main()
