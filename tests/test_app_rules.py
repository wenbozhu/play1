"""Automated tests for Step 7 checks, rules, responses, CLI app, and Option 1 reference manifest.

Run directly from repository root (no pytest required — matches official IAIL template):
    python3 tests/test_app_rules.py
Or via unittest / pytest:
    python3 -m unittest discover -s tests -v
    pytest -v
"""

from __future__ import annotations

import csv
import sys
import tempfile
import unittest
from collections import Counter
from pathlib import Path

# Allow running directly as `python3 tests/test_app_rules.py`
REPO_ROOT = Path(__file__).resolve().parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from app.app import format_response, main as cli_main, parse_yes_no_optional  # noqa: E402
from app.leaf_care_rules import (  # noqa: E402
    MAX_FILE_SIZE_BYTES,
    MajorityClassBaselineModel,
    apply_care_rules,
    run_leaf_care_pipeline,
    validate_image_input,
)
from scripts.build_leaf_metadata import (  # noqa: E402
    iter_class_images,
    map_care_group,
    resolve_class_root,
    write_metadata_csv,
)


class TestInputChecks(unittest.TestCase):
    def test_rejects_unsupported_extension(self) -> None:
        result = validate_image_input("leaf_notes.txt", check_exists=False)
        self.assertFalse(result.is_valid)
        self.assertIn(".jpg", result.error_message or "")

    def test_rejects_missing_file_when_checking_disk(self) -> None:
        result = validate_image_input("does_not_exist.jpg", check_exists=True)
        self.assertFalse(result.is_valid)
        self.assertIn("could not open", (result.error_message or "").lower())

    def test_rejects_too_small_image(self) -> None:
        result = validate_image_input(
            "tiny_leaf.jpg", width=32, height=32, file_size_bytes=2048, check_exists=False
        )
        self.assertFalse(result.is_valid)
        self.assertIn("too small", (result.error_message or "").lower())

    def test_rejects_oversized_file(self) -> None:
        result = validate_image_input(
            "huge_leaf.png",
            width=800,
            height=800,
            file_size_bytes=MAX_FILE_SIZE_BYTES + 1,
            check_exists=False,
        )
        self.assertFalse(result.is_valid)
        self.assertIn("10 MB", result.error_message or "")

    def test_accepts_valid_leaf_image(self) -> None:
        result = validate_image_input(
            "sample_leaf.jpg", width=800, height=800, file_size_bytes=120_000, check_exists=False
        )
        self.assertTrue(result.is_valid)
        self.assertIsNone(result.error_message)


class TestCareRulesAndResponses(unittest.TestCase):
    def test_low_confidence_returns_not_sure(self) -> None:
        response = apply_care_rules("Citrus Canker", confidence=0.45)
        self.assertEqual(response.status, "not_sure")
        self.assertEqual(response.care_category, "uncertain")
        self.assertIn("Not sure", response.message)

    def test_out_of_range_confidence_returns_error(self) -> None:
        response = apply_care_rules("Healthy Leaf", confidence=1.5)
        self.assertEqual(response.status, "invalid_input")
        self.assertEqual(response.care_category, "error")

    def test_healthy_leaf_response(self) -> None:
        response = apply_care_rules("Healthy Leaf", confidence=0.92)
        self.assertEqual(response.status, "ok")
        self.assertEqual(response.care_category, "healthy")
        self.assertIn("healthy", response.message.lower())

    def test_deficiency_leaf_response(self) -> None:
        response = apply_care_rules("Deficiency Leaf", confidence=0.84)
        self.assertEqual(response.status, "ok")
        self.assertEqual(response.care_category, "nutrition")
        self.assertIn("nutrient deficiency", response.message.lower())

    def test_dry_leaf_without_recent_watering_prompts_soil_check(self) -> None:
        response = apply_care_rules("Dry Leaf", confidence=0.80, recently_watered=False)
        self.assertEqual(response.status, "ok")
        self.assertEqual(response.care_category, "water_check")
        self.assertIn("2 inches", response.message)

    def test_dry_leaf_after_recent_watering_warns_about_drainage(self) -> None:
        response = apply_care_rules("Dry Leaf", confidence=0.80, recently_watered=True)
        self.assertEqual(response.status, "ok")
        self.assertEqual(response.care_category, "water_check")
        self.assertIn("drainage", response.message.lower())

    def test_disease_class_advises_confirming_before_treatment(self) -> None:
        response = apply_care_rules("Citrus Canker", confidence=0.88)
        self.assertEqual(response.status, "ok")
        self.assertEqual(response.care_category, "treatment")
        self.assertIn("Citrus Canker", response.message)
        self.assertIn("confirm", response.message.lower())


class TestCliAndEndToEndPipeline(unittest.TestCase):
    def test_parse_yes_no_optional(self) -> None:
        self.assertEqual(parse_yes_no_optional("yes"), (True, None))
        self.assertEqual(parse_yes_no_optional("no"), (False, None))
        self.assertEqual(parse_yes_no_optional(""), (None, None))
        val, err = parse_yes_no_optional("maybe")
        self.assertIsNone(val)
        self.assertIsNotNone(err)

    def test_cli_main_rejects_bad_extension_via_mock_input(self) -> None:
        answers = iter(["notes.txt", "no"])
        response = cli_main(ask=lambda _prompt: next(answers))
        self.assertEqual(response.status, "invalid_input")
        self.assertIn("Advice:", format_response(response))

    def test_pipeline_with_term1_majority_baseline_triggers_not_sure_when_prior_is_low(self) -> None:
        baseline = MajorityClassBaselineModel("Healthy Leaf", prior_probability=126 / 812)
        response = run_leaf_care_pipeline(
            "leaf.jpg",
            baseline.predict,
            width=800,
            height=800,
            file_size_bytes=50_000,
            check_exists=False,
        )
        # On the 9-class dataset, Healthy Leaf prior (~0.155) is below 0.60,
        # demonstrating why our low-confidence guardrail refuses to guess blindly.
        self.assertEqual(response.status, "not_sure")
        self.assertEqual(response.predicted_label, "Healthy Leaf")


class TestMetadataAndReferenceManifest(unittest.TestCase):
    def test_map_care_group_covers_all_four_buckets(self) -> None:
        self.assertEqual(map_care_group("Healthy Leaf"), "healthy")
        self.assertEqual(map_care_group("Dry Leaf"), "water_check")
        self.assertEqual(map_care_group("Deficiency Leaf"), "nutrition")
        self.assertEqual(map_care_group("Iron deficiency"), "nutrition")
        self.assertEqual(map_care_group("Citrus Canker"), "treatment")

    def test_write_metadata_csv_writes_expected_header_and_rows(self) -> None:
        sample_rows = [
            {
                "filename": "Healthy Leaf/img_01.jpg",
                "label": "Healthy Leaf",
                "care_group": "healthy",
                "is_readable": True,
                "file_size_kb": 42.5,
                "width": 800,
                "height": 800,
                "mean_r": 95.2,
                "mean_g": 135.8,
                "mean_b": 62.1,
                "green_ratio": 0.4633,
            }
        ]
        with tempfile.TemporaryDirectory() as tmpdir:
            out_csv = Path(tmpdir) / "leaf_metadata.csv"
            write_metadata_csv(sample_rows, out_csv)
            text = out_csv.read_text(encoding="utf-8")
            self.assertIn("filename,label,care_group,is_readable", text)
            self.assertIn("Healthy Leaf/img_01.jpg,Healthy Leaf,healthy,True", text)

    def test_reference_manifest_and_splits_match_siam2024_counts(self) -> None:
        manifest = REPO_ROOT / "data" / "reference_class_manifest.csv"
        self.assertTrue(manifest.is_file(), "Expected data/reference_class_manifest.csv to exist")
        with manifest.open(encoding="utf-8") as handle:
            rows = list(csv.DictReader(handle))
        self.assertEqual(len(rows), 1354)
        counts = Counter(r["label"] for r in rows)
        self.assertEqual(len(counts), 9)
        self.assertEqual(counts["Healthy Leaf"], 210)
        self.assertEqual(counts["Anthracnose"], 100)

        # Verify 60/20/20 splits are disjoint and cover all 1,354 rows
        splits_dir = REPO_ROOT / "data" / "splits"

        def read_filenames(csv_path: Path) -> set[str]:
            with csv_path.open(encoding="utf-8") as handle:
                return {r["filename"] for r in csv.DictReader(handle)}

        train_files = read_filenames(splits_dir / "reference_train.csv")
        val_files = read_filenames(splits_dir / "reference_val.csv")
        test_files = read_filenames(splits_dir / "reference_test_LOCKED.csv")
        self.assertEqual((len(train_files), len(val_files), len(test_files)), (812, 271, 271))
        self.assertTrue(train_files.isdisjoint(val_files))
        self.assertTrue(train_files.isdisjoint(test_files))
        self.assertTrue(val_files.isdisjoint(test_files))

    def test_resolve_class_root_unwraps_nested_zip_and_ignores_macosx(self) -> None:
        with tempfile.TemporaryDirectory() as tmpdir:
            raw = Path(tmpdir) / "raw"
            nested = raw / "Original Dataset"
            (nested / "Healthy Leaf").mkdir(parents=True)
            (nested / "Dry Leaf").mkdir(parents=True)
            (raw / "__MACOSX" / "Original Dataset").mkdir(parents=True)
            (nested / "Healthy Leaf" / "h1.jpg").write_bytes(b"fake")
            (nested / "Dry Leaf" / "d1.jpg").write_bytes(b"fake")
            (raw / "__MACOSX" / "Original Dataset" / "._h1.jpg").write_bytes(b"fake")

            self.assertEqual(resolve_class_root(raw), nested)
            found = [(lbl, p.name) for lbl, p in iter_class_images(raw)]
            self.assertEqual(found, [("Dry Leaf", "d1.jpg"), ("Healthy Leaf", "h1.jpg")])


if __name__ == "__main__":
    unittest.main(verbosity=2)
