# Lemon Leaf Health Assistant (IAI League — AI Engineers)

> **Competition Track:** [International AI League (IAIL)](https://iaileague.org/#/engineers/term-1/guide/) — **AI Engineers** (Grades 6–12 · Advanced)  
> **Project Field:** Farming  
> **Selected Dataset (Option 1):** *Comprehensive Lemon Leaf Disease Dataset* (Siam et al., 2024 — Mendeley Data `10.17632/44nrn4593f.1`, **CC BY 4.0**)  
> **Current Status:** **Steps 1–8 reference artifacts completed** below; **Step 9** (final team roles, real student user interviews, and Coach Portal submission before **Dec 31, 2026, 12:00 PM ET**) is intentionally left open for the team and coach.

One-line summary: **Lemon Leaf Health Assistant classifies a photo of a lemon tree leaf into healthy, dry/water-stress, nutrient-deficiency, or 6 common disease/pest conditions so growers know which care check to do first.**

---

## Term 1 Artifacts Status (Steps 1–8 Reference Ready; Step 9 Open)

| Rubric Criterion (10 pts) | Artifact(s) in This Repo | Status |
| :--- | :--- | :--- |
| **1. Problem & users** *(2 pts)* | `README.md` (*The problem* & *Our users*), [docs/USER_INTERVIEWS_REFERENCE.md](docs/USER_INTERVIEWS_REFERENCE.md), [docs/USER_INTERVIEWS_TEMPLATE.md](docs/USER_INTERVIEWS_TEMPLATE.md) | **Reference ready** *(replace sample interviews with 3 real interviews before Step 9)* |
| **2. Requirements, metric & App Design Sheet** *(2 pts)* | `README.md` (*Requirements* & *Measure of success*), filled PDF [docs/app-design-sheet.pdf](docs/app-design-sheet.pdf), [docs/APP_DESIGN_SHEET.md](docs/APP_DESIGN_SHEET.md) | **Reference ready** |
| **3. Dataset & 3 exploration facts** *(2 pts)* | `README.md` (*Dataset*), [data/reference_class_manifest.csv](data/reference_class_manifest.csv), [docs/images/class_distribution.png](docs/images/class_distribution.png), [scripts/build_leaf_metadata.py](scripts/build_leaf_metadata.py) | **Reference ready** *(download `Original Dataset.zip` locally to add pixel RGB stats)* |
| **4. Baseline scored on validation & explained** *(2 pts)* | Executed [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb), `data/splits/reference_*.csv`, `README.md` (*Baseline score* & *Results table*) | **Reference ready** *(exact 60/20/20 validation metrics; test set locked)* |
| **5. Repository & Step 9 Submission** *(2 pts)* | Runnable [app/app.py](app/app.py), [app/leaf_care_rules.py](app/leaf_care_rules.py), [tests/test_app_rules.py](tests/test_app_rules.py), [docs/COACH_GUIDE.md](docs/COACH_GUIDE.md) | **Step 9 open** *(fill Team roles, verify incognito link, upload ZIP to Coach Portal)* |

---

## The problem

> *Coach reference problem statement for Option 1 (see [docs/USER_INTERVIEWS_REFERENCE.md](docs/USER_INTERVIEWS_REFERENCE.md); update after completing real user interviews).*

**Backyard citrus growers and small community garden caretakers** have a problem with **telling whether stressed lemon tree leaves need water checks, fertilizer/nutrients, or disease/pest treatment** when **inspecting their trees each week during the growing season**.  
We know because **yellowing, curling, drying, and spotting look very similar to non-experts, and 3 potential growers told us they often guess wrong — watering or spraying unnecessarily instead of fixing the real cause**.  
Our AI will **classify a single lemon leaf photo into one of 9 leaf health categories (mapped to Healthy, Water Check, Nutrition, or Disease/Pest Treatment)** from **1,354 expert-labeled RGB lemon leaf photos (Siam et al., 2024, CC BY 4.0)**, so that **growers** can **take the right first inspection step early and prevent fruit loss**.  
We will know it works if **in Term 2 our trained model beats the Term 1 majority-class baseline (0.155 validation accuracy, 0.030 macro-F1, 0.000 non-healthy recall) and reaches at least 0.80 macro-F1 and ≥ 0.85 non-healthy recall on the validation set**.

---

## Our users

> **[COACH REFERENCE ONLY]** Replace these benchmark notes with honest notes from **3 real people your team interviews** using [docs/USER_INTERVIEWS_TEMPLATE.md](docs/USER_INTERVIEWS_TEMPLATE.md). Do not write real names — use "User 1, 2, 3".

| User | What they told us *(Coach Reference)* | What we changed because of it |
| :--- | :--- | :--- |
| **User 1** *(Backyard Meyer lemon grower)* | "When leaves curl or turn yellow, I can't tell underwatering from overwatering or iron deficiency — adding extra water once made root rot worse." | Added optional `recently_watered` input and a Dry Leaf safety rule warning growers to check drainage/roots if watered within 3 days. |
| **User 2** *(Community garden volunteer)* | "Volunteers sometimes want to spray pesticide immediately after seeing spots; I'd want the app to say when it's unsure and remind us to verify first." | Added `confidence < 0.60 → "Not sure"` guardrail and cautious confirm-before-spraying wording on all disease/pest messages. |
| **User 3** *(Local nursery staff member)* | "People take blurry photos in deep shadow, and missing an active pest or blight hurts a tree way more than an extra manual leaf check." | Added input validation (`.jpg/.jpeg/.png`, `≥ 64×64` px, `≤ 10 MB`) and chose **Macro-F1 + Non-Healthy Recall** over accuracy alone. |

---

## Requirements

1. **Input validation:** Reject unsupported file extensions, missing/empty files, files `> 10 MB`, or images smaller than `64×64` pixels with a clear error message before calling the model.
2. **Uncertainty guardrail:** Whenever the model's top probability is `< 0.60`, return `"Not sure"` and ask for a clearer photo in bright, even light rather than guessing.
3. **Safety care rules:** Never auto-prescribe chemical sprays; for `Dry Leaf`, ask/check recent watering so growers inspect soil moisture or drainage before adding water.
4. **Model quality target (Term 2–3):** Beat the Term 1 majority-class baseline on the held-out 20% validation set, reaching **Macro-F1 ≥ 0.80** and **Non-Healthy Recall ≥ 0.85** (without touching the locked test set until Term 3).

---

## Measure of success and why

* **Metric:** **Macro-F1** across all 9 classes, alongside **Non-Healthy Recall** (catching any leaf that needs water, nutrition, or treatment) and **Validation Accuracy**.
* **Why this metric:** Accuracy alone hides critical failures when classes are imbalanced or split across many categories. Missing a spreading disease or pest (`Bacterial Blight`, `Citrus Canker`, `Spider Mites`) risks losing an entire harvest, while a false alarm only prompts a quick visual check — so Macro-F1 (equal weight to all 9 classes, including rare ones like `Anthracnose`) plus Non-Healthy Recall directly reflect real grower risk.
* **Target:** Beat the Term 1 majority-class baseline (`0.030` Macro-F1, `0.000` Non-Healthy Recall, `0.155` Accuracy) and achieve **≥ 0.80 Macro-F1** and **≥ 0.85 Non-Healthy Recall** on validation in Term 2.

---

## Dataset (Option 1 — Step 5 & Step 6)

| Item | Details |
| :--- | :--- |
| **Source** | Siam, A. K. M. F. K., Bishshash, P., Nirob, M. A. S., Mamun, S. B., Assaduzzaman, M., & Noori, S. R. H. (2024), *Comprehensive Lemon Leaf Disease Dataset for Advanced Detection and Sustainable Agriculture*, Mendeley Data V1 — https://data.mendeley.com/datasets/44nrn4593f/1 (DOI: `10.17632/44nrn4593f.1`; companion *Data in Brief* 58:111244 paper: https://pmc.ncbi.nlm.nih.gov/articles/PMC11732584/) |
| **Licence** | **CC BY 4.0** (Creative Commons Attribution 4.0 International — verified on Mendeley Data) |
| **Size** | **1,354 original RGB images** (`800×800` px, `.jpg`) across 9 classes *(using `Original Dataset.zip` only; the separate 9,000-image `Augmented Dataset.zip` is excluded from splitting to prevent data leakage)* |
| **Features (inputs)** | RGB lemon leaf photos (captured via iPhone 14 Plus in real orchards); `scripts/build_leaf_metadata.py` extracts tabular summary features (`width`, `height`, `file_size_kb`, `mean_r`, `mean_g`, `mean_b`, `green_ratio`) |
| **Label (what we predict)** | Expert-verified leaf class (`9` classes): `Healthy Leaf`, `Deficiency Leaf`, `Dry Leaf`, `Anthracnose`, `Bacterial Blight`, `Citrus Canker`, `Curl Virus`, `Sooty Mould`, `Spider Mites` *(also mapped into `4` grower `care_group` actions: `healthy`, `nutrition`, `water_check`, `treatment`)* |

No private data: see [data/README.md](data/README.md).

### 3 Real Exploration Facts (Step 6 — from Executed Notebook)

![Option 1 Lemon Leaf Dataset Class Distribution](docs/images/class_distribution.png)

1. **Missing values & image consistency:** All **1,354 original images** are standardized to **`800×800` pixels** in `.jpg` format with **0 missing labels** and **0 unreadable entries** in the verified manifest ([data/reference_class_manifest.csv](data/reference_class_manifest.csv)). *(Note: Mendeley Data's raw ZIP download uses a browser verification gate, so pixel-level RGB statistics `mean_r`/`mean_g`/`mean_b`/`green_ratio` are left blank in the reference manifest and populate automatically once you unzip `Original Dataset.zip` into `data/raw/` and run `scripts/build_leaf_metadata.py`.)*
2. **Class counts & 2.10× imbalance:** Class sizes range from **210** (`Healthy Leaf`, 15.5%) down to **100** (`Anthracnose`, 7.4%) — a **2.10× imbalance ratio**:
   * `Healthy Leaf`: 210 (15.5%) | `Deficiency Leaf`: 193 (14.3%) | `Dry Leaf`: 186 (13.7%)
   * `Citrus Canker`: 178 (13.1%) | `Sooty Mould`: 153 (11.3%) | `Curl Virus`: 115 (8.5%)
   * `Spider Mites`: 114 (8.4%) | `Bacterial Blight`: 105 (7.8%) | `Anthracnose`: 100 (7.4%)
3. **Surprising pattern (why accuracy alone misleads):** **84.5% (1,144 / 1,354)** of all leaves require grower action (`treatment` 56.5%, `nutrition` 14.3%, `water_check` 13.7%), yet because disease/pest issues are split across 6 separate classes, **`Healthy Leaf` (15.5%) is still the single largest individual class**. Also, the dataset authors note that `Bacterial Blight` and `Citrus Canker` lesions look visually similar — an important error mode to inspect in Term 2–3.

---

## App Design Sheet & Architecture (Step 7)

* **Completed Reference PDF (official IAIL template):** [docs/app-design-sheet.pdf](docs/app-design-sheet.pdf)
* **Full Markdown specification:** [docs/APP_DESIGN_SHEET.md](docs/APP_DESIGN_SHEET.md)

```text
[1. Input]  ->  [2. Checks]  ->  [3. Model]  ->  [4. Rules]  ->  [5. Response]
Leaf photo      .jpg/.png,       Own model       conf < 0.60,    Clear grower
+ watered?      <= 10 MB,        (9 classes,     dry-leaf soil   advice, retake,
(optional)      >= 64x64 px      no external     check, confirm  or error msg
                                 AI APIs)        before spraying
```

---

## Baseline score (Step 8 — Verified on Validation Set)

From executed [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb) using a single reproducible stratified split (`random_state=42`):
* **Train:** `812` images (60.0%) → `data/splits/reference_train.csv`
* **Validation:** `271` images (20.0%) → `data/splits/reference_val.csv`
* **Test (LOCKED until Term 3):** `271` images (20.0%) → `data/splits/reference_test_LOCKED.csv` *(never inspected or scored)*

* **Primary 9-class baseline (`DummyClassifier(strategy="most_frequent")`):**
  * Always predicts: **`Healthy Leaf`**
  * **Validation Accuracy:** **`0.155`** (`42 / 271`)
  * **Validation Macro-F1:** **`0.030`**
  * **Validation Non-Healthy Recall:** **`0.000`** *(misses all 229 stressed/deficient/diseased leaves in validation!)*
* **Comparison — 4-class care-group baseline (`healthy` / `water_check` / `nutrition` / `treatment`):**
  * Always predicts: **`treatment`**
  * **Validation Accuracy:** **`0.565`** (`153 / 271`) | **Validation Macro-F1:** **`0.180`** *(0.000 recall on `healthy`, `nutrition`, and `water_check`)*
* **Why this proves we need a real ML model:** Even though accuracy jumps from `0.155` to `0.565` if we collapse classes into 4 care groups, a majority-class guesser fails growers completely in both setups — either telling everyone their sick tree is healthy (`0.000` non-healthy recall) or telling everyone to spray for disease (`0.000` recall on healthy, water-stressed, and nutrient-deficient leaves).

---

## Results table

| Term | Model | Task | Split Evaluated | Accuracy | Macro-F1 | Non-Healthy Recall | Notes |
| :--- | :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Term 1** | Majority-class (`DummyClassifier`) | 9 leaf classes | Validation (`n=271`) | **0.155** | **0.030** | **0.000** | Always predicts `Healthy Leaf` |
| **Term 1** | Majority-class (`DummyClassifier`) | 4 care groups *(comparison)* | Validation (`n=271`) | **0.565** | **0.180** | **1.000** | Always predicts `treatment`; 0.000 recall on healthy/nutrition/water |
| **Term 2** | *Planned: Random Forest on RGB/HSV features* | 9 leaf classes | Validation (`n=271`) | *Pending* | *Pending* | *Pending* | Simple tabular image-feature benchmark |
| **Term 2** | *Planned: Lightweight CNN / MobileNet transfer learning* | 9 leaf classes | Validation (`n=271`) | *Pending* | *Pending* | *Pending* | Trained on `train`, tuned on `val` |
| **Term 3** | *Final selected model* | 9 leaf classes | Locked Test (`n=271`) | *Locked* | *Locked* | *Locked* | Opened **once** in Term 3 only |

**Final test score:** *Locked until Term 3 — `test_LOCKED.csv` has never been inspected or scored.*

---

## Error analysis

* **Term 1 baseline error pattern:** Every single non-healthy validation example (`229 / 271` leaves across 8 conditions) is misclassified as `Healthy Leaf`. In Term 2, we will inspect the validation confusion matrix specifically for visually similar pairs noted by Siam et al. (2024) — especially `Bacterial Blight` vs. `Citrus Canker` and `Anthracnose` vs. `Citrus Canker`.

---

## Responsible AI checklist

- [x] **Privacy:** Zero faces, full names, addresses, school names, or private personal data in our dataset, code, or design sheet.
- [x] **Bias:** Documented geographic/camera bias (single region in Bangladesh, single iPhone 14 Plus camera, 2.10× class imbalance) in *Limitations* below.
- [x] **Credits:** Dataset (Siam et al., 2024, CC BY 4.0), libraries, and AI assistance are explicitly credited.
- [x] **Limitations:** Documented clearly below and baked into our `"Not sure"`, drainage-check, and confirm-before-spraying safety rules.

---

## How to run it

```bash
# 1. Run all automated Step 7 rule, CLI, and manifest tests (stdlib only — no pip needed)
python3 tests/test_app_rules.py

# 2. Run the interactive Term 1 CLI app
python3 app/app.py

# 3. (After downloading Original Dataset.zip into data/raw/) Extract real pixel metadata:
pip install -r requirements.txt
python3 scripts/build_leaf_metadata.py --input-dir data/raw --output-csv data/leaf_metadata.csv
```

* **Notebooks:** Open [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb) in Jupyter or Google Colab (already executed with saved outputs on the verified 1,354-row reference manifest; automatically switches to `data/leaf_metadata.csv` once local images are scanned).

---

## Example inputs and expected outputs

| # | Input | Expected Output |
| :--- | :--- | :--- |
| 1 | `leaf_notes.txt` | `Status: invalid_input (error)` — *"Please upload a .jpg, .jpeg, or .png photo of a single leaf."* |
| 2 | Valid `800×800` photo (`Term 1 baseline`, prior `0.155 < 0.60`) | `Status: not_sure (uncertain)` — *"Not sure about this leaf photo. Please retake the picture in bright, even light with one leaf centered."* |
| 3 | Valid photo predicted `Dry Leaf` (`0.80`), `recently_watered=yes` | `Status: ok (water_check)` — *"Dry leaf signs detected, but you noted recent watering or rain. Check soil drainage and roots before adding more water."* |
| 4 | Valid photo predicted `Citrus Canker` (`0.88`), `recently_watered=skip` | `Status: ok (treatment)` — *"Possible Citrus Canker detected. Inspect nearby leaves to confirm symptoms and consult a local gardening extension guide before applying treatment."* |

---

## Team roles *(TODO — Step 9)*

> **[TODO — Step 9]** Fill in first names or initials only and what each student completed before posting in the Coach Portal.

| Team member | Role | What they did |
| :--- | :--- | :--- |
| `[Student 1 initials]` | `[e.g., User research & App Design Sheet]` | `[TODO — Step 9]` |
| `[Student 2 initials]` | `[e.g., Dataset & Step 6 exploration]` | `[TODO — Step 9]` |
| `[Student 3 initials]` | `[e.g., Baseline notebook, app & tests]` | `[TODO — Step 9]` |
| `Coach` | `Coach & reviewer` | `Project guidance, Step 4/8/9 check-ins, Coach Portal submission` |

---

## Help and AI we used

* **People who helped us:** Our coach guided project scoping, dataset licensing verification, and check-ins.
* **AI tools we used:** Antigravity (generative AI coding assistant) was used during coach setup to scaffold the repository layout, write reference guides, fill the reference App Design Sheet PDF, and build the starter metadata script, baseline notebook, rule pipeline, and unit tests. `[TODO — Step 9: Add what students wrote, modified, verified, and replaced themselves.]`
* **Datasets & libraries:**
  * Comprehensive Lemon Leaf Disease Dataset (Siam et al., 2024, Mendeley Data DOI `10.17632/44nrn4593f.1`, Licence: **CC BY 4.0**; companion *Data in Brief* 58:111244 article, PMC11732584).
  * Official IAI League AI Engineers templates (https://iaileague.org/#/engineers/term-1/guide/).
  * Python libraries: `pandas`, `numpy`, `scikit-learn`, `matplotlib`, `Pillow`.
* **External AI APIs:** None. In compliance with IAI League rules, this app never calls outside AI services (such as the ChatGPT API).

---

## Limitations

* **Geographic & camera bias:** All 1,354 original images were captured in one region (Jamalpur, Bangladesh) using a single smartphone model (iPhone 14 Plus), so accuracy may drop on different cameras, harsh shadows, or different citrus varieties.
* **Single-species scope:** Trained only on **lemon** leaves — it should not be trusted on unrelated trees (such as apple or avocado) without new labeled data.
* **Photo-only limits for watering & early stress:** Early underwatering, root rot, and internal nutrient imbalances may not be uniquely visible from one detached leaf photo; our app explicitly pairs predictions with soil/drainage checks.
* **Reference manifest pending local ZIP unzip:** Mendeley Data's raw ZIP download requires browser verification, so pixel RGB columns are populated once the team downloads `Original Dataset.zip` locally and runs `scripts/build_leaf_metadata.py`.
