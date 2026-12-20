# Where to Get Licensed Public Datasets (Fruit Tree Leaf Photos)

Step 5 requires an open-licensed public dataset (or safe self-collected data) with **5 documented fields**: **Source, Licence, Size, Features, and Label**. Missing the licence drops the Dataset score from 2 pts to 1 pt.

---

## 1. Best Free Repositories for Licensed Public Data

Avoid scraping random photos from Google Images or blogs (usually copyrighted). Use research repositories that explicitly display a licence:

| Site | Account Needed? | Where to Find the Licence | Notes |
| :--- | :--- | :--- | :--- |
| **[Mendeley Data](https://data.mendeley.com)** | **No** (direct download) | Right sidebar / bottom under **Licence** (almost always `CC BY 4.0`) | Includes a ready-made citation box |
| **[Zenodo](https://zenodo.org)** | **No** (direct download) | Right sidebar under **Rights / License** (`CC BY 4.0`) | Filter searches by *Dataset* and *Open* |
| **[Hugging Face Datasets](https://huggingface.co/datasets)** | **No** (public datasets) | Licence badge at the top of the **Dataset card** | Loads directly in Colab via Python `datasets` |
| **[Kaggle Datasets](https://www.kaggle.com/datasets)** | Yes (free account) | Right sidebar under **Metadata → License** | **Skip** datasets marked `Unknown` |
| **[UCI ML Repository](https://archive.ics.uci.edu)** | **No** | Directly on each dataset page (`CC BY 4.0`) | Best for tabular CSV datasets |

### Licence Quick Check
* **Safe to use:** `CC0 1.0` (Public Domain), `CC BY 4.0` (cite authors + DOI + licence), `CC BY-SA 3.0 / 4.0` (cite authors + share-alike), `CC BY-NC 4.0` (non-commercial student/competition use with attribution).
* **Avoid:** `Unknown` / no licence listed, copyrighted web scrapes, or any images containing faces or personal data.

---

## 2. Verified Fruit Tree Leaf Datasets (Ready to Download)

> **Scope tip:** No single public RGB leaf dataset covers *all* fruit trees + water + nutrition + every disease at once. Picking **one fruit tree species** (especially **lemon or orange citrus**) keeps the project clean, focused, and achievable across Terms 1–3.

### Option A — Best All-in-One Match (Water/Dry + Nutrition + Diseases/Pests)
* **Name:** *Comprehensive Lemon Leaf Disease Dataset for Advanced Detection and Sustainable Agriculture* (Siam et al., 2024)
* **Direct Link (no login):** https://data.mendeley.com/datasets/44nrn4593f/1
* **DOI:** `10.17632/44nrn4593f.1`
* **Licence:** **CC BY 4.0**
* **Size:** **1,354 original smartphone photos** (800×800 `.jpg`) + a separate 9,000-image augmented folder.
* **Classes (9):** `Healthy Leaf`, `Deficiency Leaf` *(nutrition)*, `Dry Leaf` *(water/dehydration)*, `Anthracnose`, `Bacterial Blight`, `Citrus Canker`, `Curl Virus`, `Sooty Mould`, `Spider Mites`.
* **Why we recommend it:** Manageable size for Colab/CPU, real farm lighting, and maps naturally either to all 9 classes or to 4 actionable care groups (`Healthy`, `Needs Water Check`, `Needs Nutrition`, `Needs Disease/Pest Treatment`).
* **Critical rule:** Use **only** the `Original Dataset` (1,354 images) for your 60/20/20 split. Do **not** split the `Augmented Dataset` folder (that leaks rotated copies of the same leaf into validation and test).

### Option B — Best for Specific Nutrient Deficiencies + Diseases/Pests (Orange Trees)
* **Name:** *CitrusUAT: A Dataset of Orange (Citrus sinensis) Leaves for Abnormality Detection* (Gómez-Flores et al., 2023/2024)
* **Direct Link (no login):** https://zenodo.org/records/8294078
* **DOI:** `10.5281/zenodo.8294078`
* **Licence:** **CC BY 4.0** *(cite the authors' 2024 Data in Brief paper)*
* **Size:** **953 color images** + binary leaf masks (~1.9 GB ZIP).
* **Classes (12):** `Healthy`; 5 specific nutrient deficiencies (`Iron`, `Magnesium`, `Manganese`, `Nitrogen`, `Zinc`); 2 diseases (`Huanglongbing [HLB]` qPCR-confirmed, `Greasy spot`); 4 pest classes (`Texas citrus mite`, `Red scale`, `Red scale sequelae`, `Citrus leafminer`).
* **Tradeoff:** No water-stress class and dark studio box backgrounds, but scientifically rigorous for nutrition vs. disease/pest treatment.

### Option C — Larger Real-Field Citrus Dataset (17,609 Original Images)
* **Name:** *Large-Scale Lemon Leaf Disease and Pest Image Dataset from Bangladesh* (Arifen et al., 2025/2026)
* **Direct Link (no login):** https://data.mendeley.com/datasets/8d9fv6kpt3/1
* **Licence:** **CC BY 4.0**
* **Size:** 17,609 original farm images (no synthetic augmentation) across 18 classes (including `Healthy`, `Dry Leaf`, deficiency/herbivory, and major citrus diseases/pests). Consider filtering to 4–6 core classes.

### Option D — Focused Alternatives (Single Need or Different Fruit Tree)
* **Nutrient Deficiencies Only (Banana):** https://data.mendeley.com/datasets/7vpdrbdkd4/1 — **CC BY 4.0**, ~3,000 raw images (7,000+ augmented) covering `Healthy` + 8 specific nutrients (B, Ca, Fe, K, Mg, Mn, S, Zn). *(Split raw images only; note that a few leaves with multiple deficiencies appear in multiple folders.)*
* **Water / Drought Stress Only (Olive Trees):** https://data.mendeley.com/datasets/22j26tpk63/1 — **CC BY 4.0**, 1,440 side-view + 1,440 top-view RGB tree images (~8.6 GB) + `Growth.xlsx` (1,520 rows, 175 KB) across 4 irrigation levels (100%, 50%, 25%, 0%).
* **Apple / Peach / Cherry / Grape Disease (PlantVillage):** https://huggingface.co/datasets/mohanty/PlantVillage — **CC BY-SA 3.0**, 54,306 images total; easy to filter to just **Apple** (4 classes: Healthy, Scab, Black rot, Cedar apple rust) and includes `leaf_id` to prevent same-leaf leakage.
* **Pear Disease + Severity (DiaMOS Plant):** https://zenodo.org/records/5557313 — **CC BY 4.0**, 3,006 pear leaf field images (healthy, spot, curl, slug) + 4 severity levels (13.1 GB ZIP).

---

## 3. Step-by-Step Download & Setup (Using Option A)

1. Visit https://data.mendeley.com/datasets/44nrn4593f/1 and verify **Licence: CC BY 4.0**.
2. Click **Download All** to save the ZIP archive.
3. Unzip the archive and copy **only** the `Original Dataset/` class folders into `data/raw/` inside this repo (for example: `data/raw/Healthy Leaf/`, `data/raw/Deficiency Leaf/`, `data/raw/Dry Leaf/`, etc.).
   * `data/raw/` is already in `.gitignore` so the large image archive will **not** be pushed to GitHub.
4. Generate the Term 1 CSV table:
   ```bash
   python3 scripts/build_leaf_metadata.py --input-dir data/raw --output-csv data/leaf_metadata.csv
   ```
5. Optionally copy **2–3 small sample images per class** into `data/sample_images/<class_name>/` so judges can inspect sample inputs directly in GitHub.
6. Run `notebooks/01_explore_and_baseline.ipynb` to complete Step 6 and Step 8!
