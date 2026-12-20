# Data Directory (`data/`)

## Why `data/raw/` Is Not Committed to GitHub
Large image datasets (hundreds of MB to several GB) should stay out of Git so the repository stays fast and under the Coach Portal's 25 MB ZIP backup limit. `data/raw/` is listed in `.gitignore`.

## How to Populate This Folder (Step 5)
1. Pick **one** open-licensed dataset from [../docs/DATASET_OPTIONS.md](../docs/DATASET_OPTIONS.md) (recommended: the **CC BY 4.0** [Comprehensive Lemon Leaf Disease Dataset](https://data.mendeley.com/datasets/44nrn4593f/1)).
2. Download and unzip the **original (unaugmented)** class folders into `data/raw/`:
   ```text
   data/raw/
   ├── Healthy Leaf/
   ├── Deficiency Leaf/
   ├── Dry Leaf/
   ├── Anthracnose/
   ├── Bacterial Blight/
   ├── Citrus Canker/
   ├── Curl Virus/
   ├── Sooty Mould/
   └── Spider Mites/
   ```
   > **Never split pre-augmented image folders!** Always split original images 60/20/20 first and only augment the training set in Term 2.
3. Run the metadata builder script from the repository root:
   ```bash
   python3 scripts/build_leaf_metadata.py --input-dir data/raw --output-csv data/leaf_metadata.csv
   ```
4. Commit `data/leaf_metadata.csv` (small CSV) and optionally place **2–3 small sample images per class** inside `data/sample_images/<class_name>/` so judges can inspect sample inputs directly in GitHub.
5. After running `notebooks/01_explore_and_baseline.ipynb`, `data/splits/` will contain `train.csv`, `val.csv`, and `test.csv`. **Keep `test.csv` locked and untouched until Term 3.**
