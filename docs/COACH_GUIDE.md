# Coach Guide — IAI League AI Engineers (Term 1 & Season Overview)

This guide summarizes the **International AI League (IAIL) — AI Engineers** project structure, scoring rubric, coach check-ins, and submission checklist based on the official guide at https://iaileague.org/#/engineers/term-1/guide/.

---

## 1. Season Big Picture (100 Points Total)

A team of **1 to 5 students** (an individual counts as a 1-person team) builds **one project across all three terms**:

| Component | Points | Scope |
| :--- | :--- | :--- |
| **Term 1–3 Theory Exams** | 30 pts (3 × 10) | Individual scores (Term 1 covers Python algorithms, NumPy/pandas, probability/stats, vectors & loss) |
| **Term 1–3 Practical Milestones** | 30 pts (3 × 10) | Shared team score across Terms 1, 2, and 3 |
| **International Finals** *(Jun 10–12, 2027)* | 40 pts | Live presentation, demo, and **individual oral defense** |

* **Finals qualification:** Teams averaging **≥ 30 / 60** after Term 3 qualify for International Finals.
* **Term 1 Practical Deadline:** **December 31, 2026, before 12:00 PM (noon) US Eastern Time**.
  * You can update and re-upload in the [Coach Portal](https://iaileague.org/portal/) as often as needed before the deadline; the latest version saved before noon ET is scored.
* **Core Scope Rule:** One clear yes/no or category question; one trained model compared against a simple baseline. A neural network is never required, no paid API/subscription is required, and projects **must not** call outside AI services (such as the ChatGPT API).

---

## 2. All 9 Steps of Term 1 (With Coach Check-Ins)

| Step | Task | Repo Artifact | Coach Check-In? |
| :--- | :--- | :--- | :--- |
| **Step 1** | Pick 1 of 6 fields *(we chose **Farming**)* | `README.md` §1 | — |
| **Step 2** | Choose a problem passing the 6 tests + interview ≥ 3 real users | `README.md` §3, `docs/USER_INTERVIEWS_TEMPLATE.md` | Supervise interviews if students are < 13 |
| **Step 3** | Pick 2–4 measurable requirements & the measure of success (+ why) | `README.md` §4 | Verify metric matches real error cost |
| **Step 4** | Create GitHub repo with `README` and first commit | This repository | **YES — Coach check-in** |
| **Step 5** | Choose a licensed public (or safe self-collected) dataset; record source, licence, size, features, label | `README.md` §5, `docs/DATASET_OPTIONS.md`, `data/README.md` | Verify licence is explicit (never "Unknown") & no private info |
| **Step 6** | Explore the dataset & write down **3 real facts** (missing values, class counts, 1 surprising pattern) | `notebooks/01_explore_and_baseline.ipynb`, `README.md` §5 | Verify numbers come from actual code output |
| **Step 7** | Fill in the 5-box **App Design Sheet** (`Input → Checks → Model → Rules → Response`) | `docs/APP_DESIGN_SHEET.md`, official PDF saved to `docs/app-design-sheet.pdf`, `app/leaf_care_rules.py`, `tests/test_app_rules.py` | Confirm Engineers write rules/responses as tested Python functions |
| **Step 8** | Split 60/20/20 once (`random_state=42`, stratified), **lock test set until Term 3**, run `DummyClassifier(strategy="most_frequent")`, record & explain validation score | `notebooks/01_explore_and_baseline.ipynb`, `README.md` §6 | **YES — Coach check-in** |
| **Step 9** | Commit cleanly (≥ 2 meaningful verb-first commits) and submit via Coach Portal | GitHub link + ZIP backup (≤ 25 MB) | **YES — Coach check-in before posting** |

---

## 3. Term 1 Scoring Rubric (10 Points)

| Criterion | Full Credit (2 pts) | Half Credit (1 pt) | Zero (0 pts) |
| :--- | :--- | :--- | :--- |
| **1. Problem & users** | Real problem, why it matters, honest notes from ≥ 3 potential users | Vague problem or thin user notes | Missing |
| **2. Requirements & metric** | 2–4 measurable requirements, chosen metric with clear reason, complete App Design Sheet | Metric without reason or incomplete design sheet | Missing |
| **3. Dataset** | Source, licence, size, features & label recorded + 3 real exploration facts | Dataset named but unexplored, or **licence missing** | Missing |
| **4. Baseline** | Simple baseline scored on **validation set** and explained | Score given without train/val split or without metric | Missing |
| **5. Repository** | GitHub repo with README, runnable starter code, and ≥ 2 meaningful commits | Little/non-running code or only 1 commit | Missing |

---

## 4. Coach Check-In Questions for Steps 5–9

Use these quick checks during your team meetings so students understand everything they'll later defend orally:

### Step 5 & Step 6 Check (Data & Exploration)
1. *Where did this dataset come from, and what exact licence allows us to use it?*
2. *Did we make sure we only used the **original** images (not pre-augmented copies) before splitting?*
3. *Can you show me the code output that proves each of your 3 exploration facts?*
4. *Are large raw image folders excluded in `.gitignore` so the repo stays lightweight?*

### Step 7 Check (App Design Sheet)
1. *Walk me through all 5 steps: `Input → Checks → Model → Rules → Response`.*
2. *What happens if someone uploads a corrupted file, a tiny photo, or a blurry leaf where the model isn't confident?*
3. *For `Dry Leaf`, what extra check does the app remind the grower to do (since photos alone can't measure soil moisture)?*
4. *Did we write unit tests in `tests/test_app_rules.py` for every rule and error message?*

### Step 8 Check (Baseline — Required Coach Check-In)
1. *Show me the exact `train_test_split` code: is it 60% train / 20% validation / 20% test with `random_state=42` and `stratify=y`?*
2. *Confirm `X_test` / `y_test` was **never** inspected or scored.*
3. *What class does `DummyClassifier(strategy="most_frequent")` always predict, and why does its score on our chosen metric prove we need a real model in Term 2?*
4. *Sanity check: If accuracy is suspiciously high (like 100%), check for data leakage or accidentally evaluating on the training set.*

### Step 9 Check (Commit & Submit — Required Coach Check-In)
1. *Does `Restart & Run All` succeed cleanly in `notebooks/01_explore_and_baseline.ipynb` with relative paths (no `C:\Users\...` or `/Users/...`)?*
2. *Do `python3 -m unittest discover -s tests -v` tests pass?*
3. *Are there at least 2 meaningful, verb-first commits (e.g., `Add lemon leaf metadata and 3 exploration facts`, `Record 60/20/20 split and majority-class baseline score`)?*
4. *Are team roles and all outside/coach/AI help honestly declared in `README.md`?*
5. *Does the GitHub repository (and any Google Colab link) open **without signing in** when tested in a private/incognito browser window?*
6. *Did you prepare a **ZIP snapshot (≤ 25 MB)** to upload alongside the repository link in the Coach Portal?*

---

## 5. Under-13, Privacy & Portal Rules

* **Under-13 GitHub rule:** Students under 13 commit locally on their computer or Colab; a parent or coach pushes commits to an adult GitHub account. Never share logins/passwords.
* **User privacy:** Never put faces, full names, addresses, school names, medical records, or API secrets into the repo or dataset.
* **Who submits:** The **coach** submits and updates project work in the [Coach Portal](https://iaileague.org/portal/) (login uses registration email + 6-digit emailed verification code, no password). Students do not submit directly.
* **Official Starter Kit Links:**
  * Term 1 Guide: https://iaileague.org/#/engineers/term-1/guide
  * Full-Credit Example (*Plant Pal*): https://iaileague.org/#/engineers/term-1/guide/example
  * Official App Design Sheet PDF: https://iaileague.org/kits/app-design-sheet.pdf
  * Official Template ZIP: https://iaileague.org/kits/engineers/engineers-template-repo.zip
  * Official Baseline Notebook: https://iaileague.org/kits/engineers/Term1_Baseline.ipynb
  * Git & GitHub Cheat Sheet PDF: https://iaileague.org/kits/engineers/git-cheat-sheet.pdf
