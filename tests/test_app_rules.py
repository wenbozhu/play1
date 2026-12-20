"""Unit tests for Step 7 input checks, post-model care rules, and helper functions.

Run with either:
    python3 -m unittest discover -s tests -v
or:
    pytest -v
"""

from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from app.leaf_care_rules import (
    MAX_FILE_SIZE_BYTES,
    MajorityClassBaselineModel,
    apply_care_rules,
    run_leaf_care_pipeline,
    validate_image_input,
)
from scripts.build_leaf_metadata import map_care_group, write_metadata_csv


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


class TestEndToEndPipelineAndMetadataHelpers(unittest.TestCase):
    def test_pipeline_with_term1_majority_baseline_triggers_not_sure_when_prior_is_low(self) -> None:
        baseline = MajorityClassBaselineModel("Healthy Leaf", prior_probability=0.155)
        response = run_leaf_care_pipeline(
            "leaf.jpg",
            baseline.predict,
            width=800,
            height=800,
            file_size_bytes=50_000,
            check_exists=False,
        )
        # On a balanced 9-class dataset, a majority-class prior (~0.155) is below 0.60,
        # which demonstrates why our low-confidence guardrail refuses to guess blindly!
        self.assertEqual(response.status, "not_sure")
        self.assertEqual(response.predicted_label, "Healthy Leaf")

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


if __name__ == "__main__":
    unittest.main()
