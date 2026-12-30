"""Scan class-labeled leaf photo folders and build data/leaf_metadata.csv.

Usage (from repository root):
    python3 scripts/build_leaf_metadata.py --input-dir data/raw --output-csv data/leaf_metadata.csv

Each immediate subdirectory of --input-dir is treated as a class label (e.g.,
"Healthy Leaf", "Deficiency Leaf", "Dry Leaf", "Citrus Canker"). Output paths
are stored relative to --input-dir so the CSV stays portable across computers
and Google Colab.
"""

from __future__ import annotations

import argparse
import csv
from pathlib import Path
from typing import Dict, Iterable, List

ALLOWED_EXTENSIONS = {".jpg", ".jpeg", ".png"}


def map_care_group(label: str) -> str:
    """Group fine-grained leaf labels into 4 grower care actions.

    Returns one of: 'healthy', 'water_check', 'nutrition', or 'treatment'.
    """
    normalized = label.strip().lower()
    if "healthy" in normalized:
        return "healthy"
    if "dry" in normalized or "drought" in normalized or "wilt" in normalized:
        return "water_check"
    if "deficien" in normalized or "nutrient" in normalized:
        return "nutrition"
    return "treatment"


IGNORED_DIR_NAMES = {"__MACOSX"}


def resolve_class_root(input_dir: Path) -> Path:
    """Unwrap a single nested archive wrapper folder (e.g., data/raw/Original Dataset/)."""
    current = input_dir
    while True:
        subdirs = sorted(
            p for p in current.iterdir()
            if p.is_dir() and not p.name.startswith(".") and p.name not in IGNORED_DIR_NAMES
        )
        direct_images = [
            p for p in current.iterdir()
            if p.is_file() and p.suffix.lower() in ALLOWED_EXTENSIONS
        ]
        if len(subdirs) == 1 and not direct_images:
            child_subdirs = [
                p for p in subdirs[0].iterdir()
                if p.is_dir() and not p.name.startswith(".") and p.name not in IGNORED_DIR_NAMES
            ]
            if len(child_subdirs) >= 2:
                current = subdirs[0]
                continue
        return current


def iter_class_images(input_dir: Path) -> Iterable[tuple[str, Path]]:
    """Yield (class_label, image_path) pairs sorted deterministically."""
    class_root = resolve_class_root(input_dir)
    for class_dir in sorted(
        p for p in class_root.iterdir()
        if p.is_dir() and not p.name.startswith(".") and p.name not in IGNORED_DIR_NAMES
    ):
        label = class_dir.name
        for img_path in sorted(class_dir.rglob("*")):
            if (
                img_path.is_file()
                and not img_path.name.startswith(".")
                and img_path.suffix.lower() in ALLOWED_EXTENSIONS
            ):
                yield label, img_path


def extract_image_features(image_path: Path) -> Dict[str, object]:
    """Read basic image dimensions and mean RGB color statistics via Pillow."""
    try:
        from PIL import Image, ImageStat
    except ImportError as exc:
        raise RuntimeError(
            "Pillow is required to read image pixels. Install it with: pip install Pillow"
        ) from exc

    file_size_kb = round(image_path.stat().st_size / 1024.0, 2)
    try:
        with Image.open(image_path) as img:
            rgb = img.convert("RGB")
            width, height = rgb.size
            mean_r, mean_g, mean_b = ImageStat.Stat(rgb).mean
            total_rgb = mean_r + mean_g + mean_b
            green_ratio = mean_g / total_rgb if total_rgb > 0 else 0.0
            return {
                "is_readable": True,
                "file_size_kb": file_size_kb,
                "width": width,
                "height": height,
                "mean_r": round(mean_r, 2),
                "mean_g": round(mean_g, 2),
                "mean_b": round(mean_b, 2),
                "green_ratio": round(green_ratio, 4),
            }
    except Exception:
        # Leave numeric fields empty so Step 6 missing-value checks catch corrupt images.
        return {
            "is_readable": False,
            "file_size_kb": file_size_kb,
            "width": "",
            "height": "",
            "mean_r": "",
            "mean_g": "",
            "mean_b": "",
            "green_ratio": "",
        }


def build_metadata_rows(input_dir: Path) -> List[Dict[str, object]]:
    """Build metadata dictionaries for all images found under class subfolders."""
    class_root = resolve_class_root(input_dir)
    if class_root != input_dir:
        print(f"Auto-detected nested class folder root: {class_root}")
    rows: List[Dict[str, object]] = []
    for label, img_path in iter_class_images(class_root):
        rel_path = img_path.relative_to(class_root).as_posix()
        feats = extract_image_features(img_path)
        rows.append(
            {
                "filename": rel_path,
                "label": label,
                "care_group": map_care_group(label),
                **feats,
            }
        )
    return rows


def write_metadata_csv(rows: List[Dict[str, object]], output_csv: Path) -> None:
    """Write metadata rows to a CSV file."""
    fieldnames = [
        "filename",
        "label",
        "care_group",
        "is_readable",
        "file_size_kb",
        "width",
        "height",
        "mean_r",
        "mean_g",
        "mean_b",
        "green_ratio",
    ]
    output_csv.parent.mkdir(parents=True, exist_ok=True)
    with output_csv.open("w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Build data/leaf_metadata.csv from class-labeled leaf image folders."
    )
    parser.add_argument(
        "--input-dir",
        type=Path,
        default=Path("data/raw"),
        help="Directory containing one subfolder per class label (default: data/raw).",
    )
    parser.add_argument(
        "--output-csv",
        type=Path,
        default=Path("data/leaf_metadata.csv"),
        help="Output CSV path (default: data/leaf_metadata.csv).",
    )
    args = parser.parse_args()

    if not args.input_dir.exists():
        raise SystemExit(
            f"Input directory '{args.input_dir}' does not exist. "
            "Download a licensed dataset first (see docs/DATASET_OPTIONS.md)."
        )

    rows = build_metadata_rows(args.input_dir)
    if not rows:
        raise SystemExit(
            f"No .jpg/.jpeg/.png images found in class subfolders under '{args.input_dir}'."
        )

    write_metadata_csv(rows, args.output_csv)
    unreadable = sum(1 for row in rows if not row["is_readable"])
    print(f"Wrote {len(rows)} rows to {args.output_csv} ({unreadable} unreadable images).")


if __name__ == "__main__":
    main()
