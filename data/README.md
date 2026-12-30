# Data Card (`data/`)

## Selected Dataset (Option 1 — Verified CC BY 4.0)
* **Dataset:** *Comprehensive Lemon Leaf Disease Dataset for Advanced Detection and Sustainable Agriculture* (Siam et al., 2024)
* **Direct Link (no login needed in browser):** https://data.mendeley.com/datasets/44nrn4593f/1
* **DOI:** `10.17632/44nrn4593f.1` | **Licence:** **CC BY 4.0**
* **Companion Paper:** *Data in Brief* 58:111244 (PMC11732584) — https://pmc.ncbi.nlm.nih.gov/articles/PMC11732584/
* **Size:** **1,354 original images** (`800×800` px `.jpg`, ~355 MB `Original Dataset.zip`) across 9 classes.
* **Features & Label:** Extracted into `data/leaf_metadata.csv` (`filename`, `label`, `care_group`, `is_readable`, `file_size_kb`, `width`, `height`, `mean_r`, `mean_g`, `mean_b`, `green_ratio`). Target: `label` (9 lemon leaf classes), mapped to 4 grower care actions (`care_group`: `healthy`, `nutrition`, `water_check`, `treatment`).

---

## How to Build `data/leaf_metadata.csv` & Splits (~2 Minutes)
1. Open https://data.mendeley.com/datasets/44nrn4593f/1 in your web browser and click **Download** on **`Original Dataset.zip`** (~355 MB).
   > **Important:** Do **not** split `Augmented Dataset.zip` (9,000 augmented copies) — splitting pre-augmented images leaks rotated copies of the same leaf into validation and test.
2. Unzip the 9 class folders into `data/raw/` (already listed in `.gitignore`, so large raw images will never bloat Git):
   ```text
   data/raw/
   ├── Anthracnose/        (100 images)
   ├── Bacterial Blight/   (105 images)
   ├── Citrus Canker/      (178 images)
   ├── Curl Virus/         (115 images)
   ├── Deficiency Leaf/    (193 images)
   ├── Dry Leaf/           (186 images)
   ├── Healthy Leaf/       (210 images)
   ├── Sooty Mould/        (153 images)
   └── Spider Mites/       (114 images)
   ```
3. Run the metadata script to extract real RGB/green-ratio features into `data/leaf_metadata.csv`:
   ```bash
   python3 scripts/build_leaf_metadata.py --input-dir data/raw --output-csv data/leaf_metadata.csv
   ```
4. Run **Restart & Run All** in `notebooks/01_explore_and_baseline.ipynb` — it loads `data/leaf_metadata.csv`, generates `docs/images/class_distribution.png`, prints per-class RGB summaries, and writes the frozen 60/20/20 stratified splits (`random_state=42`):
   * `data/splits/train.csv` (`812` rows, 60%)
   * `data/splits/val.csv` (`271` rows, 20%)
   * `data/splits/test_LOCKED.csv` (`271` rows, 20%) — **LOCKED UNTIL TERM 3. Do not inspect or score on this file in Term 1 or Term 2.**
5. Optionally copy **2–3 small sample images per class** into `data/sample_images/<class_name>/` (keeping total repo size well under the 25 MB Coach Portal ZIP limit).

## Privacy Rule (Never Commit)
* Never store faces, real names, addresses, emails, school names, or private files in `data/`. Keep any sensitive local scratch files inside `data/private/` (gitignored).

