"""IAIL Engineers — Command-Line App for the Lemon Leaf Health Assistant.

Follows the official 5-step IAI League architecture:
    Input -> Checks -> Model -> Rules -> Response

In Term 1, this uses the MajorityClassBaselineModel (always predicts
"Healthy Leaf" with training prior ~0.155, which safely triggers our
"Not sure" rule because 0.155 < 0.60). In Term 2, replace the baseline
with your team's trained image/feature classifier.

Run from repository root:
    python3 app/app.py
"""

from __future__ import annotations

import sys
from pathlib import Path
from typing import Callable, Optional, Tuple

# Ensure repository root is importable when invoked as `python3 app/app.py`
REPO_ROOT = Path(__file__).resolve().parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from app.leaf_care_rules import (  # noqa: E402
    CareResponse,
    MajorityClassBaselineModel,
    run_leaf_care_pipeline,
)

APP_NAME = "Lemon Leaf Health Assistant (IAIL Engineers — Term 1 Baseline)"

# Term 1 training-set majority class from Siam et al. (2024) 60% train split (126 / 812 = 0.155)
TERM1_BASELINE_MODEL = MajorityClassBaselineModel(
    most_frequent_label="Healthy Leaf",
    prior_probability=126 / 812,
)


def parse_yes_no_optional(text: str) -> Tuple[Optional[bool], Optional[str]]:
    """Parse optional yes/no/blank grower answer for recent watering."""
    cleaned = text.strip().lower()
    if cleaned in ("", "skip", "unknown", "u"):
        return None, None
    if cleaned in ("y", "yes", "true", "1"):
        return True, None
    if cleaned in ("n", "no", "false", "0"):
        return False, None
    return None, "Please type 'yes', 'no', or press Enter to skip."


def read_image_dimensions(image_path: Path) -> Tuple[Optional[int], Optional[int]]:
    """Read (width, height) using Pillow if installed; return (None, None) otherwise."""
    try:
        from PIL import Image

        with Image.open(image_path) as img:
            return img.size
    except ImportError:
        return None, None
    except Exception:
        # Unreadable/corrupt image is signaled as (0, 0) so Checks rejects it cleanly.
        return 0, 0


def format_response(response: CareResponse) -> str:
    """Format a CareResponse for clear terminal display."""
    lines = [f"Status: {response.status} ({response.care_category})"]
    if response.predicted_label is not None and response.confidence is not None:
        lines.append(
            f"Model prediction: {response.predicted_label} (confidence: {response.confidence:.1%})"
        )
    lines.append(f"Advice: {response.message}")
    return "\n".join(lines)


def main(
    ask: Callable[[str], str] = input,
    model_predict_fn: Optional[Callable[[Path], Tuple[str, float]]] = None,
) -> CareResponse:
    """Interactive Step 1-5 CLI loop."""
    print(APP_NAME)
    print("Note: Educational prototype trained on lemon leaf photos (CC BY 4.0).")
    print()

    raw_path = ask("Path to lemon leaf photo (.jpg/.jpeg/.png): ").strip()
    while True:
        raw_water = ask("Was the tree watered or rained on in the last 3 days? (yes/no/Enter to skip): ")
        recently_watered, err = parse_yes_no_optional(raw_water)
        if err is None:
            break
        print("  " + err)

    path = Path(raw_path)
    width, height = read_image_dimensions(path) if path.is_file() else (None, None)

    predictor = model_predict_fn or TERM1_BASELINE_MODEL.predict
    response = run_leaf_care_pipeline(
        path,
        predictor,
        recently_watered=recently_watered,
        width=width,
        height=height,
        check_exists=True,
    )
    print()
    print(format_response(response))
    return response


if __name__ == "__main__":
    main()
