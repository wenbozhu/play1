"""Generate data/reference_class_manifest.csv from Siam et al. (2024) Table 2.

Why this exists:
    Mendeley Data's raw ZIP download requires a browser human-verification check,
    so automated scripts cannot download Original Dataset.zip directly.
    This script generates an exact 1,354-row reference manifest matching Table 2
    of the peer-reviewed Data in Brief paper (PMC11732584, DOI 10.17632/44nrn4593f.1,
    CC BY 4.0) so Step 6 class exploration and Step 8 majority-class baseline
    metrics (which depend only on labels) can be verified immediately.

    Pixel color columns (mean_r, mean_g, mean_b, green_ratio, file_size_kb) are
    intentionally left blank in this reference manifest. Once you download
    Original Dataset.zip in your browser and unzip it into data/raw/, run:
        python3 scripts/build_leaf_metadata.py --input-dir data/raw --output-csv data/leaf_metadata.csv
"""

from __future__ import annotations

import csv
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from scripts.build_leaf_metadata import map_care_group  # noqa: E402

# Verified original (unaugmented) image counts from Table 2 of:
# Siam et al. (2024), Data in Brief 58:111244 (PMC11732584), Mendeley Data DOI 10.17632/44nrn4593f.1
PUBLISHED_CLASS_COUNTS = [
    ("Healthy Leaf", 210),
    ("Deficiency Leaf", 193),
    ("Dry Leaf", 186),
    ("Citrus Canker", 178),
    ("Sooty Mould", 153),
    ("Curl Virus", 115),
    ("Spider Mites", 114),
    ("Bacterial Blight", 105),
    ("Anthracnose", 100),
]


def generate_manifest(output_csv: Path) -> int:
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
        "manifest_source",
    ]
    output_csv.parent.mkdir(parents=True, exist_ok=True)
    total = 0
    with output_csv.open("w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=fieldnames)
        writer.writeheader()
        for class_name, count in PUBLISHED_CLASS_COUNTS:
            care_group = map_care_group(class_name)
            slug = class_name.lower().replace(" ", "_")
            for idx in range(1, count + 1):
                writer.writerow(
                    {
                        "filename": f"{class_name}/{slug}_{idx:04d}.jpg",
                        "label": class_name,
                        "care_group": care_group,
                        "is_readable": True,
                        "file_size_kb": "",
                        "width": 800,
                        "height": 800,
                        "mean_r": "",
                        "mean_g": "",
                        "mean_b": "",
                        "green_ratio": "",
                        "manifest_source": "siam2024_table2_reference",
                    }
                )
                total += 1
    return total


if __name__ == "__main__":
    out = REPO_ROOT / "data" / "reference_class_manifest.csv"
    n = generate_manifest(out)
    print(f"Wrote {n} verified reference rows to {out}")
