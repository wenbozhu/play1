# Trigger Ai-Lemon Leaf Health Assistant

> IAIL Engineers template. Replace every part in [square brackets] and delete the hints in *italics* when you are done.

Trigger AI sorts a single lemon leaf photo into 9 health categories to tell growers whether their tree is healthy or needs water, nutrients, or pest and disease care.

## The problem

Backyard citrus growers and community garden caretakers have a problem with telling whether stressed lemon leaves need water, fertilizer, or pest and disease treatment when they inspect their trees each week. We know because yellowing, curling, and spotting look almost identical to everyday gardeners, and 3 growers told us they often guess wrong—watering or spraying unnecessarily instead of fixing the real issue. Our AI will sort a single lemon leaf photo into 9 health categories (grouped into Healthy, Water Check, Nutrition, or Disease/Pest Treatment) from 1,354 labeled leaf photos (Siam et al., 2024, CC BY 4.0), so that growers can take the right first step early and save their fruit. We will know it works if recall of sick or stressed leaves beats our Term 1 baseline of 0.000 to reach at least 0.85 on our validation set.

*Example: Busy plant owners have a problem with forgetting to water when they are away for a few days. We know because we saw two dried-out plants in our classroom and 3 users told us they never know when to water. Our AI will predict whether a plant needs water from soil dryness, days since watering, temperature and sunlight, so that plant owners can water at the right time. We will know it works if validation accuracy beats the baseline by at least 15 percentage points.*

## Our users

Notes from talking to 3 people who would use the app.
| User | What they told us | What we changed because of it |
|---|---|---|
|Backyard Meyer lemon grower|"When leaves curl or turn yellow, I can't tell underwatering from overwatering or iron deficiency—adding extra water once made root rot worse." |Added a recent watering/rain check so Dry Leaf results tell growers to test soil moisture 2 inches deep and check root drainage before adding water. |
| Community garden volunteer |"Volunteers sometimes want to spray pesticide right after seeing spots; I'd want the app to say when it's unsure and remind us to check." |Made the AI say "Not sure" when confidence is under 0.60, and added a confirm-before-spraying reminder instead of recommending chemical sprays. |
| Local plant nursery staff member | "People bring blurry photos taken in deep shadow, and missing an active pest or blight hurts a tree way more than an extra manual check."|Blocked tiny or broken photos (under 64×64 pixels) before running the AI, and chose recall of sick or stressed leaves as our main measure of success.|

## Requirements

2 to 4 things the app must do. Each one must be **measurable**.

1. Block broken files, unsupported file types, files over 10 MB, or images smaller than 64×64 pixels with a clear error message before running the AI.

2. If the AI's top confidence score is under 0.60, say "Not sure" and ask for a clearer photo in bright, even light instead of guessing.

3. Never recommend chemical sprays; for Dry Leaf results, ask about recent rain or watering so growers check soil moisture 2 inches deep or check root 
drainage before adding water.

## Measure of success and why

- **Metric:** recall of sick or stressed leaves
- **Why this metric:** Missing a spreading infection like Citrus Canker or Spider Mites can ruin an entire harvest, while a false alarm only takes a quick manual check. So we care most about catching every tree that needs help, even if it means a few extra checks.
- **Target:** Catch at least 85% of sick or stressed leaves (recall ≥ 0.85) on the validation set, beating our Term 1 baseline of 0.000.

## Dataset

| Item | Details |
|---|---|
| Source | Siam et al. (2024), *Comprehensive Lemon Leaf Disease Dataset for Advanced Detection and Sustainable Agriculture*, Mendeley Data V1 — https://data.mendeley.com/datasets/44nrn4593f/1 (DOI: `10.17632/44nrn4593f.1`; companion *Data in Brief* 58:111244 paper: https://pmc.ncbi.nlm.nih.gov/articles/PMC11732584/) |
| Licence | **CC BY 4.0** (Creative Commons Attribution 4.0 International) |
| Size | **1,354 original `.JPG` images** (`1000×1000` pixels each, ~355 MB `Original Dataset.zip`); extracted table `data/leaf_metadata.csv` has **1,354 rows and 11 columns** (with 4 sample photos in `data/examples/`). The separate 9,000-image `Augmented Dataset.zip` is excluded from splitting to prevent data leakage. |
| Features (inputs) | RGB lemon leaf photos (captured on an iPhone 14 Plus), summarized in `data/leaf_metadata.csv` as `width`, `height`, `file_size_kb`, `mean_r`, `mean_g`, `mean_b`, and `green_ratio`. |
| Label (what we predict) | `label` across **9 lemon leaf classes** (`Healthy Leaf`, `Deficiency Leaf`, `Dry Leaf`, `Anthracnose`, `Bacterial Blight`, `Citrus Canker`, `Curl Virus`, `Sooty Mould`, `Spider Mites`), mapped via `care_group` into **4 grower care actions** (`healthy`, `nutrition`, `water_check`, `treatment`). |

No private data: see [data/README.md](data/README.md).

### Exploration: 3 real facts we found

1. **Missing values & uniform resolution:** All **1,354 images** in `data/leaf_metadata.csv` are readable (`is_readable = True`), have **0 missing values** across all 11 columns, and have identical **`1000×1000` pixel** `.JPG` dimensions (file sizes range from `118.4 KB` to `403.1 KB`, mean `257.2 KB`).
2. **Class counts & 2.10× class imbalance:** Class counts range from **210** (`Healthy Leaf`, 15.5%) down to **100** (`Anthracnose`, 7.4%):
   - `Healthy Leaf`: 210 (15.5%) | `Deficiency Leaf`: 193 (14.3%) | `Dry Leaf`: 186 (13.7%)
   - `Citrus Canker`: 178 (13.1%) | `Sooty Mould`: 153 (11.3%) | `Curl Virus`: 115 (8.5%)
   - `Spider Mites`: 114 (8.4%) | `Bacterial Blight`: 105 (7.8%) | `Anthracnose`: 100 (7.4%)
3. **Surprising patterns:**
   - **84.5% (1,144 / 1,354)** of all leaves are sick or stressed (`treatment`: 765, `nutrition`: 193, `water_check`: 186), yet because issues are divided across 8 separate classes, `Healthy Leaf` (15.5%) is still the single largest class.
   - In the extracted image statistics, `Dry Leaf` has the highest mean red value (`mean_r = 187.3`) and lowest greenness (`green_ratio = 0.351`), while `Healthy Leaf` has the **smallest average JPEG file size** (`199.9 KB` vs. `291.1 KB` for `Citrus Canker`, because smooth uniform leaves compress more cleanly than spotted or scabby leaves). Meanwhile, `Anthracnose` has the highest whole-image `green_ratio` (`0.397`) because small spots sit on mostly green leaves—showing why whole-image average RGB alone will not replace localized texture/lesion features in Term 2.

**Split:** 60% train (`812` rows → `data/splits/train.csv`), 20% validation (`271` rows → `data/splits/val.csv`), and 20% test (`271` rows → `data/splits/test_LOCKED.csv`), stratified by `label` with `random_state=42`. The test set stays untouched until Term 3.

## App design sheet

See [docs/APP_DESIGN_SHEET.md](docs/APP_DESIGN_SHEET.md) for the full 5-box App Design Sheet (`Input → Checks → Model → Rules → Response`), including input validation bounds (`<= 10 MB`, `>= 64×64` px, `.jpg/.jpeg/.png`), the `< 0.60` `"Not sure"` guardrail, the `Dry Leaf` soil/drainage safety rule, and cautious confirm-before-spraying responses.

## Baseline score

The simplest possible "model" we must beat (from [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb), fit on `data/splits/train.csv` and scored on `data/splits/val.csv`, `n = 271`):

- **Baseline:** Majority class (`DummyClassifier(strategy="most_frequent")`) — always predicts **`Healthy Leaf`**.
- **Validation recall of sick or stressed leaves (main metric):** **`0.000`** (`0 / 229` sick or stressed leaves caught — misses every single tree that needs water, nutrition, or treatment).
- **Validation accuracy:** **`0.155`** (`42 / 271`) | **Validation Macro-F1:** **`0.030`**.
- **4-class care-group comparison:** Grouping classes into 4 care actions (`healthy`, `nutrition`, `water_check`, `treatment`) causes the majority baseline to always predict **`treatment`**, raising accuracy to **`0.565`** (`153 / 271`) and Macro-F1 to **`0.180`**, but getting **`0.000`** recall on `healthy`, `nutrition`, and `water_check` leaves.
- **Why this proves we need a real ML model:** In both views, guessing the most frequent class fails growers completely—either calling every sick tree healthy (`0.000` recall of sick/stressed leaves) or telling every grower to spray for disease.

## Results table

| Model | Validation recall (sick/stressed) | Validation accuracy | Validation Macro-F1 | Notes |
|---|---|---|---|---|
| Baseline (majority class, 9 leaf classes) | **0.000** (0/229) | 0.155 (42/271) | 0.030 | Term 1 — always predicts `Healthy Leaf` |
| Baseline (majority class, 4 care groups) | 1.000 *(flags all)* | 0.565 (153/271) | 0.180 | Term 1 comparison — always predicts `treatment`; 0.000 recall on healthy/nutrition/water |
| Model 1 (e.g., Random Forest on RGB/file-size stats) | *Pending* | *Pending* | *Pending* | Term 2 tabular benchmark |
| Model 2 (e.g., Lightweight CNN / MobileNet) | *Pending* | *Pending* | *Pending* | Term 2 image model (Target: recall ≥ 0.85) |

**Final test score:** *Locked until Term 3 — `data/splits/test_LOCKED.csv` stays untouched until then.*

## Error analysis

- **Term 1 baseline error pattern:** Every single sick or stressed leaf in the validation set (`229 / 271`, 84.5%) is misclassified as `Healthy Leaf`.
- **What we will focus on in Term 2:** Inspect the validation confusion matrix for visually similar disease pairs documented by Siam et al. (2024)—especially `Bacterial Blight` vs. `Citrus Canker` and `Anthracnose` vs. `Citrus Canker`—and check that our image model catches localized leaf spots where whole-image RGB averages overlap with `Healthy Leaf`.

## Responsible AI checklist

- [x] **Privacy:** No real names, faces, contact details, school names, or other personal data appear in our dataset, code, screenshots, or documentation (sensitive local files stay in gitignored `data/private/`).
- [x] **Bias:** Documented single-region (Jamalpur, Bangladesh), single-camera (iPhone 14 Plus), single-species (lemon leaves only), and 2.10× class imbalance biases in *Limitations* below.
- [x] **Credits:** Dataset (Siam et al., 2024, CC BY 4.0), libraries, official templates, and outside/AI help are listed with links and licences below.
- [x] **Limitations:** Documented when the app may be wrong and added `"Not sure"` (`confidence < 0.60`), soil/drainage check, and confirm-before-spraying safety rules.

## How to run it

```bash
# Install dependencies (for local notebook/metadata work)
python3 -m venv .venv && source .venv/bin/activate
pip install -r libs.txt

# Run the app and automated tests
python3 app/app.py
python3 tests/test_app.py
```

Notebooks: open [notebooks/01_explore_and_baseline.ipynb](notebooks/01_explore_and_baseline.ipynb) in Google Colab or Jupyter (reads `data/leaf_metadata.csv`, checks 3 exploration facts, creates the 60/20/20 splits in `data/splits/`, and computes the validation baseline).

## Example inputs and expected outputs

Matches [docs/APP_DESIGN_SHEET.md](docs/APP_DESIGN_SHEET.md):

| # | Input | Expected output |
|---|---|---|
| 1 | `leaf_notes.txt` (unsupported extension) | `Please upload a .jpg, .jpeg, or .png photo of a single leaf.` |
| 2 | Valid lemon leaf photo with confidence `< 0.60` (e.g., Term 1 baseline prior `0.155`) | `Not sure about this leaf photo. Please retake the picture in bright, even light with one leaf centered.` |
| 3 | `Dry Leaf` (`0.80`), recently watered = `yes` | `Dry leaf signs detected, but you noted recent watering or rain. Check soil drainage and roots before adding more water.` |
| 4 | `Citrus Canker` (`0.88`), recently watered = `skip` | `Possible Citrus Canker detected. Inspect nearby leaves to confirm symptoms and consult a local gardening extension guide before applying treatment.` |

## Team roles

Use first names or initials only. *(TODO: fill in before final submission.)*

| Team member | Role | What they did |
|---|---|---|
| [Initials] | Data & exploration lead | Built `data/leaf_metadata.csv`, verified 3 exploration facts, created frozen 60/20/20 splits |
| [Initials] | App design & tests | Completed App Design Sheet, input checks, safety rules, and unit tests |
| [Initials] | User research & README | Conducted 3 grower interviews, wrote requirements, success metric, and README |

## Help and AI we used

Be honest. Using help is fine — hiding it is not.

- **People who helped us:** Our coach guided project scoping, dataset licensing verification, and repository/split reviews.
- **AI tools we used:** `[TODO: list any AI tools used, what the team asked, and what the team wrote/verified themselves.]` No external AI APIs (such as the ChatGPT API) are called by our app.
- **Datasets, templates & libraries:**
  - *Comprehensive Lemon Leaf Disease Dataset* (Siam et al., 2024, Mendeley Data DOI `10.17632/44nrn4593f.1`, Licence: **CC BY 4.0**; companion *Data in Brief* 58:111244 article, PMC11732584).
  - Official IAI League AI Engineers templates (https://iaileague.org/#/engineers/term-1/guide/).
  - Python libraries: `numpy`, `pandas`, `scikit-learn`, `Pillow`, `jupyter`, `pytest` (listed in `libs.txt`).

## Limitations

- **Geographic & camera bias:** All 1,354 original photos were collected in one region (Jamalpur, Bangladesh) using one phone camera (iPhone 14 Plus), so accuracy may drop on different cameras, outdoor shadows, or other citrus varieties.
- **Single-species scope:** Trained only on **lemon** leaves; should not be trusted on unrelated fruit trees (such as apple, peach, or avocado) without new labeled data.
- **Photo-only limits for watering & early stress:** A single leaf photo cannot always separate underwatering from overwatering/root rot or early internal mineral shortages—which is why our app prompts growers to check soil moisture and root drainage.
- **Class imbalance & visual overlap:** Class sizes vary by 2.10× (`Healthy Leaf` 210 vs. `Anthracnose` 100), and lesions from `Bacterial Blight` and `Citrus Canker` look visually similar even to human reviewers.

---
*© 2026 International AI Innovators League. Operated by Aziel LLC.*
