# Fruit Tree Leaf Health Assistant (IAI League — AI Engineers)

> **Competition Track:** [International AI League (IAIL)](https://iaileague.org/#/engineers/term-1/guide/) — **AI Engineers** (Grades 6–12 · Advanced)
> **Project Field:** Farming
> **Current Milestone:** Term 1 — *Problem, data and baseline* (Due **December 31, 2026, before 12:00 PM US Eastern Time**)

---

## 1. Project Overview

This repository holds our team's multi-term IAI League AI Engineers project: a machine-learning assistant that takes a **photo of a fruit tree leaf** and classifies its health condition so growers, gardeners, or families with backyard fruit trees can decide whether the tree is **healthy** or needs **water/hydration checks, nutrients, or disease/pest treatment**.

Across the three terms of the competition, this single repository grows in three stages:

| Term | Milestone | Deadline | What Lives in This Repo |
| :--- | :--- | :--- | :--- |
| **Term 1** | Problem, data, and baseline *(10 pts)* | **Dec 31, 2026 (12:00 PM ET)** | Problem statement + ≥ 3 user interviews, 2–4 requirements + metric, App Design Sheet, licensed dataset + 3 exploration facts, 60/20/20 split (test locked), majority-class baseline score, starter code + tests, ≥ 2 meaningful commits |
| **Term 2** | Build and compare *(10 pts)* | **Feb 28, 2027** | Train and tune our own real ML model(s) on `train`, compare against the Term 1 baseline on `validation` (test set stays locked) |
| **Term 3** | Validate, test, and improve *(10 pts)* | **Apr 30, 2027** | Unlock and evaluate `test` set **once**, error analysis, ≥ 5 `assert` tests, 2-user testing, updated App Design Sheet |
| **Finals** | Presentation, demo & oral defense *(40 pts)* | **Jun 10–12, 2027** | Live demo + individual oral defense (every student explains the problem, data, model, and trade-offs) |

> **Coach & Team Guides:**
> * Full competition breakdown, rubric & Coach check-ins: [docs/COACH_GUIDE.md](docs/COACH_GUIDE.md)
> * Where to download verified open-licensed fruit tree datasets: [docs/DATASET_OPTIONS.md](docs/DATASET_OPTIONS.md)
> * Step 2 user interview worksheet: [docs/USER_INTERVIEWS_TEMPLATE.md](docs/USER_INTERVIEWS_TEMPLATE.md)
> * Step 7 App Design Sheet Markdown draft: [docs/APP_DESIGN_SHEET.md](docs/APP_DESIGN_SHEET.md)

---

## 2. Term 1 Required Artifacts Checklist

Judges grade Term 1 out of **10 points** (5 criteria × 2 points). Track completion here before submitting in the [Coach Portal](https://iaileague.org/portal/):

- [ ] **1. Problem statement + notes from ≥ 3 real potential users** *(2 pts)* — Complete Section 3 below and [docs/USER_INTERVIEWS_TEMPLATE.md](docs/USER_INTERVIEWS_TEMPLATE.md).
- [ ] **2. Requirements (2–4), chosen metric + reason, and App Design Sheet** *(2 pts)* — Complete Section 4 below, finalize [docs/APP_DESIGN_SHEET.md](docs/APP_DESIGN_SHEET.md), and fill in the official [App Design Sheet PDF](https://iaileague.org/kits/app-design-sheet.pdf) (save as `docs/app-design-sheet.pdf`).
- [ ] **3. Licensed public dataset + 3 real exploration facts** *(2 pts)* — Pick and download one dataset from [docs/DATASET_OPTIONS.md](docs/DATASET_OPTIONS.md), record all 5 metadata fields in Section 5, and write 3 exploration facts from [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb).
- [ ] **4. Simple baseline scored on validation set & explained** *(2 pts)* — Run [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb) with a 60/20/20 stratified split (`random_state=42`), keep `test` locked until Term 3, and record/explain the validation score in Section 6.
- [ ] **5. Clean GitHub repository with README, runnable code & ≥ 2 meaningful commits** *(2 pts)* — Verify all scripts, notebook cells, and tests run cleanly, confirm repo/Colab links open without login, and upload a ZIP backup (≤ 25 MB) in the Coach Portal.

---

## 3. Problem Statement & User Research (Steps 1–2)

> **[TODO — Team]** Replace the placeholders below with your team's chosen fruit tree species and real notes from at least 3 potential users (backyard growers, school garden members, orchard workers, or parents who grow fruit trees). Keep user notes anonymous (first names or roles only; under-13 interviews must have a parent/coach present).

### Draft Problem Statement (IAIL Template)
> **[Who — e.g., Backyard citrus growers / community orchard volunteers]** have a problem with **[identifying whether a lemon/citrus leaf shows dehydration, nutrient deficiency, or a disease/pest issue]** when **[inspecting trees each week during the growing season]**.
> We know because **[what we observed and what 3 real users told us — see `docs/USER_INTERVIEWS_TEMPLATE.md`]**.
> Our AI will **[classify a photo of a single fruit tree leaf into its health/care category]** from **[labeled RGB leaf photos]**, so that **[growers]** can **[check soil moisture, adjust nutrients, or treat diseases early before losing fruit]**.
> We will know it works if **[e.g., it achieves at least 0.80 macro-F1 and ≥ 0.85 recall on stressed/diseased leaves on unseen validation/test photos, beating the majority-class baseline]**.

### User Interview Summary
* **User 1:** `[TODO: role/anonymized label + 2–3 sentences in their own words]`
* **User 2:** `[TODO: role/anonymized label + 2–3 sentences in their own words]`
* **User 3:** `[TODO: role/anonymized label + 2–3 sentences in their own words]`

---

## 4. Requirements, Metric & Architecture (Steps 3 & 7)

### Measurable Requirements (2–4)
> **[TODO — Team]** Adjust thresholds to match your chosen dataset and user needs.

1. **Input validation:** Reject non-image files, unreadable files, or images smaller than `64×64` pixels with a clear error message before calling the model.
2. **Safety / uncertainty guardrail:** When the model's top predicted probability is below `0.60`, display an honest `"Not sure — please retake a clear photo in even light"` response instead of guessing.
3. **Care guardrail for dry leaves:** Whenever the model flags `Dry Leaf`, remind the user to check soil moisture before watering (a photo alone cannot rule out overwatering or root issues).
4. **Performance target:** Beat the Term 1 majority-class baseline on the validation set in Term 2, targeting **macro-F1 ≥ 0.80** and **non-healthy recall ≥ 0.85**.

### Measure of Success & Why
* **Primary metric:** **Macro-F1** across all health/care classes *(plus **Recall on stressed/diseased leaves** and overall **Validation Accuracy** for comparison)*.
* **Why this metric:** Accuracy alone can look misleadingly decent if one class is much larger than others, or if a model predicts `"Healthy Leaf"` for everything. Missing an early disease, pest, or severe deficiency can cost an entire harvest, while a false alarm only prompts a quick manual check—so measuring recall on non-healthy classes and balancing across all classes with Macro-F1 matches the real cost of mistakes.

### 5-Step App Architecture (Step 7)
```text
[1. Input]  ->  [2. Checks]  ->  [3. Model]  ->  [4. Rules]  ->  [5. Response]
Leaf photo      File type,       Team's own      Low-confidence  Clear care tip
+ optional      readable image,  trained model   check + dry-    or retake/error
soil note       min size >=64px  (no external    leaf soil       message
                                 AI APIs)        moisture rule
```

* Full 5-box draft: [docs/APP_DESIGN_SHEET.md](docs/APP_DESIGN_SHEET.md)
* Implemented rules & responses starter code: [app/leaf_care_rules.py](app/leaf_care_rules.py)
* Automated rule tests: [tests/test_app_rules.py](tests/test_app_rules.py)

---

## 5. Dataset & Exploration (Steps 5–6)

> **[TODO — Team]** Choose **one** open-licensed dataset from [docs/DATASET_OPTIONS.md](docs/DATASET_OPTIONS.md), download it locally into `data/raw/` (ignored by Git), run `scripts/build_leaf_metadata.py`, and fill in the exact verified numbers below.

### Dataset Card (All 5 Fields Required for Step 5)
* **Source:** `[TODO — e.g., Siam et al. (2024), Comprehensive Lemon Leaf Disease Dataset, Mendeley Data — https://data.mendeley.com/datasets/44nrn4593f/1 (DOI: 10.17632/44nrn4593f.1)]`
* **Licence:** `[TODO — e.g., CC BY 4.0 (Creative Commons Attribution 4.0 International)]`
* **Size:** `[TODO — e.g., 1,354 original RGB images (800×800 px) — using Original Dataset only, NOT pre-augmented copies]`
* **Features:** `[TODO — RGB leaf image pixels; Term 1 metadata table extracts width, height, file_size_kb, mean_r, mean_g, mean_b, green_ratio]`
* **Label:** `[TODO — Folder/class name assigned by agricultural experts (e.g., 9 classes: Healthy Leaf, Deficiency Leaf, Dry Leaf, Anthracnose, Bacterial Blight, Citrus Canker, Curl Virus, Sooty Mould, Spider Mites — or grouped into 4 care categories)]`

### 3 Real Exploration Facts (Step 6)
> **[TODO — Team]** Run [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb) on your downloaded dataset and replace these three lines with your real numbers:

1. **Missing / unreadable values:** `[TODO — e.g., 0 unreadable images and 0 missing values across all 1,354 rows of data/leaf_metadata.csv.]`
2. **Class counts & balance:** `[TODO — e.g., Largest class is Healthy Leaf (210 images, 15.5%) and smallest is Anthracnose (100 images, 7.4%).]`
3. **One surprising pattern:** `[TODO — e.g., Dry Leaf images show a noticeably lower mean green_ratio and higher red/green balance than Healthy Leaf images.]`

---

## 6. Baseline Score & Results Table (Step 8)

* **Split policy:** Split **once** into **60% train / 20% validation / 20% test** using `train_test_split(..., random_state=42, stratify=y)` on **original (unaugmented) images only**.
* **Test set lock:** `data/splits/test.csv` is **strictly locked until Term 3**. We do not inspect, train on, or score on the test set in Term 1 or Term 2.
* **Term 1 baseline:** `DummyClassifier(strategy="most_frequent")` fit on `train` and evaluated on `validation`.

### Results Table
| Term | Model | Split Evaluated | Accuracy | Macro-F1 | Non-Healthy Recall | Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Term 1** | Majority-class (`DummyClassifier`) | Validation (20%) | `[TODO]` | `[TODO]` | `[TODO]` | Always predicts the single most common class from `train` |
| **Term 2** | `[Planned: Color/texture baseline + lightweight CNN]` | Validation (20%) | *Pending* | *Pending* | *Pending* | Trained on `train`, tuned on `validation` |
| **Term 3** | `[Final chosen model]` | Locked Test (20%) | *Locked* | *Locked* | *Locked* | Evaluated **once** in Term 3 |

### Baseline Score Explanation
> **[TODO — Team]** After running Step 8, explain in 2–3 sentences what the majority-class baseline predicted and *why* its validation score proves we need a real ML model (for example, if the most common class is `Healthy Leaf`, the baseline has `0.0` recall on every stressed/diseased leaf class).

---

## 7. Repository Layout

```text
.
├── README.md                          # Main project overview, data card, baseline & results
├── requirements.txt                   # Free Python packages (pandas, numpy, scikit-learn, pillow, pytest)
├── .gitignore                         # Keeps raw image datasets, caches, and secrets out of Git
├── docs/
│   ├── COACH_GUIDE.md                 # Full Term 1–3 guide, 10-pt rubric, check-ins & submission rules
│   ├── DATASET_OPTIONS.md             # Verified CC BY / CC BY-SA fruit tree leaf datasets & download steps
│   ├── USER_INTERVIEWS_TEMPLATE.md    # Step 2 worksheet for problem statement & ≥ 3 user notes
│   └── APP_DESIGN_SHEET.md            # Step 7 Markdown draft for the 5-box App Design Sheet PDF
├── data/
│   ├── README.md                      # How to download data locally + keep large files out of Git
│   └── sample_images/                 # (Optional) Commit 2–3 sample images per class so judges can test
├── scripts/
│   └── build_leaf_metadata.py         # Scans class folders -> creates data/leaf_metadata.csv
├── notebooks/
│   └── 01_explore_and_baseline.ipynb  # Step 6 exploration + Step 8 60/20/20 split & DummyClassifier
├── app/
│   └── leaf_care_rules.py             # Step 7 pipeline functions (Checks -> Model -> Rules -> Response)
└── tests/
    └── test_app_rules.py              # Automated tests for input checks, rules, responses & metadata script
```

---

## 8. How to Run

### 1. Run the starter app rule tests right now (no dataset download required)
```bash
python3 -m unittest discover -s tests -v
```
*(Or, if `pytest` is installed: `pytest -v`)*

### 2. Install Python dependencies (local machine or Google Colab)
```bash
pip install -r requirements.txt
```

### 3. Build `data/leaf_metadata.csv` after downloading your chosen dataset
Unzip the **original (unaugmented)** class folders into `data/raw/` (see [data/README.md](data/README.md)), then run:
```bash
python3 scripts/build_leaf_metadata.py --input-dir data/raw --output-csv data/leaf_metadata.csv
```

### 4. Run Step 6 (Exploration) and Step 8 (Baseline)
Open [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb) in Jupyter or Google Colab, run **Restart & Run All**, and copy the verified numbers into Sections 5 and 6 of this `README.md`.

---

## 9. Team Roles & Honesty Declaration

### Team Roles
> **[TODO — Team]** List each student's first name (or initials, following your team's privacy setting) and what they owned in Term 1.

* **Student 1:** `[TODO — e.g., User interviews, problem statement, App Design Sheet]`
* **Student 2:** `[TODO — e.g., Dataset download, metadata script, Step 6 data exploration]`
* **Student 3:** `[TODO — e.g., Step 8 60/20/20 split, baseline notebook, unit tests]`
* **Coach:** Guidance, check-ins (Steps 4, 8, 9), Git/account oversight for under-13 rules if applicable, and submission via the Coach Portal.

### External Code, Pretrained Models, Coach & AI Assistance Declaration
* **Starter scaffold:** The initial repository structure, competition guides, Markdown templates, metadata extraction script, baseline notebook template, and starter rule tests were prepared during coach setup with generative-AI coding assistance (Antigravity).
* **Student work:** `[TODO — Team: Clearly state which parts the students wrote, modified, explored, and verified themselves, and cite any open-source tutorials, libraries (pandas, scikit-learn, Pillow), or datasets used.]`
* **External AI APIs:** None. In compliance with IAI League rules, our app does not call external AI services (such as the ChatGPT API); all predictions come from our team's own baseline/trained model.
