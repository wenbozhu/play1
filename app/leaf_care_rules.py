"""Step 7 Starter App Pipeline: Input -> Checks -> Model -> Rules -> Response.

In IAI League AI Engineers, input checks, safety rules, and user-facing
responses are implemented as clean Python functions with their own automated
tests (see tests/test_app_rules.py and docs/APP_DESIGN_SHEET.md).

This module uses only the Python standard library so it runs anywhere without
extra setup. In Term 2, swap in your team's trained model callable in place of
MajorityClassBaselineModel (never call external AI APIs such as ChatGPT).
"""

from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path
from typing import Callable, Optional, Tuple

ALLOWED_IMAGE_EXTENSIONS = {".jpg", ".jpeg", ".png"}
MIN_IMAGE_DIMENSION_PX = 64
MAX_FILE_SIZE_BYTES = 10 * 1024 * 1024  # 10 MB
DEFAULT_CONFIDENCE_THRESHOLD = 0.60


@dataclass(frozen=True)
class ValidationResult:
    """Result of Step 2 (Checks) on an incoming leaf photo."""

    is_valid: bool
    error_message: Optional[str] = None


@dataclass(frozen=True)
class CareResponse:
    """Structured Step 5 (Response) shown to the grower."""

    status: str  # "ok", "not_sure", or "invalid_input"
    predicted_label: Optional[str]
    confidence: Optional[float]
    care_category: str  # "healthy", "water_check", "nutrition", "treatment", "uncertain", "error"
    message: str


class MajorityClassBaselineModel:
    """Term 1 simplest baseline: always predicts the most frequent training class."""

    def __init__(self, most_frequent_label: str, prior_probability: float) -> None:
        self.most_frequent_label = most_frequent_label
        self.prior_probability = prior_probability

    def predict(self, _image_path: Path) -> Tuple[str, float]:
        return self.most_frequent_label, self.prior_probability


def validate_image_input(
    image_path: str | Path,
    *,
    width: Optional[int] = None,
    height: Optional[int] = None,
    file_size_bytes: Optional[int] = None,
    check_exists: bool = True,
) -> ValidationResult:
    """Step 2 (Checks): Verify file type, readability/existence, size, and resolution."""
    path = Path(image_path)

    if path.suffix.lower() not in ALLOWED_IMAGE_EXTENSIONS:
        return ValidationResult(
            is_valid=False,
            error_message="Please upload a .jpg, .jpeg, or .png photo of a single leaf.",
        )

    if check_exists and not path.is_file():
        return ValidationResult(
            is_valid=False,
            error_message="We could not open that image file. Please check the file and try again.",
        )

    actual_size = file_size_bytes
    if actual_size is None and check_exists:
        actual_size = path.stat().st_size

    if actual_size is not None and actual_size <= 0:
        return ValidationResult(
            is_valid=False,
            error_message="We could not open that image file. Please check the file and try again.",
        )

    if actual_size is not None and actual_size > MAX_FILE_SIZE_BYTES:
        return ValidationResult(
            is_valid=False,
            error_message="This image file is larger than 10 MB. Please upload a smaller photo.",
        )

    if (width is not None and width < MIN_IMAGE_DIMENSION_PX) or (
        height is not None and height < MIN_IMAGE_DIMENSION_PX
    ):
        return ValidationResult(
            is_valid=False,
            error_message=(
                "This image is too small to inspect clearly. "
                f"Please upload a sharper photo (at least {MIN_IMAGE_DIMENSION_PX}x{MIN_IMAGE_DIMENSION_PX} pixels)."
            ),
        )

    return ValidationResult(is_valid=True)


def apply_care_rules(
    predicted_label: str,
    confidence: float,
    *,
    recently_watered: Optional[bool] = None,
    confidence_threshold: float = DEFAULT_CONFIDENCE_THRESHOLD,
) -> CareResponse:
    """Steps 4 & 5 (Rules -> Response): Turn a model prediction into safe grower advice."""
    if not (0.0 <= confidence <= 1.0):
        return CareResponse(
            status="invalid_input",
            predicted_label=None,
            confidence=None,
            care_category="error",
            message="Internal confidence score was out of range (expected 0.0 to 1.0).",
        )

    if confidence < confidence_threshold:
        return CareResponse(
            status="not_sure",
            predicted_label=predicted_label,
            confidence=round(confidence, 3),
            care_category="uncertain",
            message=(
                "Not sure about this leaf photo. Please retake the picture in bright, "
                "even light with one leaf centered."
            ),
        )

    normalized = predicted_label.strip().lower()

    if "healthy" in normalized:
        return CareResponse(
            status="ok",
            predicted_label=predicted_label,
            confidence=round(confidence, 3),
            care_category="healthy",
            message="This leaf looks healthy. Keep up your regular watering and inspection routine.",
        )

    if "deficien" in normalized or "nutrient" in normalized:
        return CareResponse(
            status="ok",
            predicted_label=predicted_label,
            confidence=round(confidence, 3),
            care_category="nutrition",
            message=(
                f"Possible nutrient deficiency detected ({predicted_label}). "
                "Check yellowing patterns across several leaves and consider a balanced "
                "fruit-tree fertilizer or soil test."
            ),
        )

    if "dry" in normalized or "drought" in normalized or "wilt" in normalized:
        if recently_watered is True:
            msg = (
                "Dry leaf signs detected, but you noted recent watering or rain. "
                "Check soil drainage and roots before adding more water."
            )
        else:
            msg = (
                "Possible water or heat stress (dry leaf). "
                "Check soil moisture 2 inches below the surface before watering deeply."
            )
        return CareResponse(
            status="ok",
            predicted_label=predicted_label,
            confidence=round(confidence, 3),
            care_category="water_check",
            message=msg,
        )

    return CareResponse(
        status="ok",
        predicted_label=predicted_label,
        confidence=round(confidence, 3),
        care_category="treatment",
        message=(
            f"Possible {predicted_label} detected. Inspect nearby leaves to confirm symptoms "
            "and consult a local gardening extension guide before applying treatment."
        ),
    )


def run_leaf_care_pipeline(
    image_path: str | Path,
    model_predict_fn: Callable[[Path], Tuple[str, float]],
    *,
    recently_watered: Optional[bool] = None,
    width: Optional[int] = None,
    height: Optional[int] = None,
    file_size_bytes: Optional[int] = None,
    check_exists: bool = True,
    confidence_threshold: float = DEFAULT_CONFIDENCE_THRESHOLD,
) -> CareResponse:
    """Full 5-step pipeline: Input -> Checks -> Model -> Rules -> Response."""
    check = validate_image_input(
        image_path,
        width=width,
        height=height,
        file_size_bytes=file_size_bytes,
        check_exists=check_exists,
    )
    if not check.is_valid:
        return CareResponse(
            status="invalid_input",
            predicted_label=None,
            confidence=None,
            care_category="error",
            message=check.error_message or "Invalid image input.",
        )

    label, confidence = model_predict_fn(Path(image_path))
    return apply_care_rules(
        label,
        confidence,
        recently_watered=recently_watered,
        confidence_threshold=confidence_threshold,
    )
