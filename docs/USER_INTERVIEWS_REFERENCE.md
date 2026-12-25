# Step 2 Coach Reference — Problem Statement & Sample User Interviews

> **[COACH REFERENCE ONLY — DO NOT SUBMIT THESE SAMPLE INTERVIEWS AS YOUR OWN]**
> IAI League judges require **honest notes from at least 3 real potential users** whom your team actually interviewed (rubric: *Problem & users, 2 pts*).
> Use this file as a **quality benchmark** showing the level of specificity judges look for, then fill in your team's real conversations in [USER_INTERVIEWS_TEMPLATE.md](USER_INTERVIEWS_TEMPLATE.md) and copy them into `README.md`.

---

## 1. Six Problem Tests (Option 1 — Lemon Leaf Health Assistant)

- [x] **1. Real and specific:** Focuses on diagnosing visible leaf issues on **lemon (citrus) trees** — distinguishing healthy leaves, dry/dehydrated leaves, nutrient-deficient leaves, and 6 common diseases/pests.
- [x] **2. Reachable users:** Backyard citrus growers, family/school gardeners, and local nursery staff are easy to interview in Term 1 and test with in Term 3.
- [x] **3. AI actually helps:** Visual leaf symptoms (yellowing chlorosis, raised canker lesions, white/tan anthracnose spots, spider mite stippling, black sooty mould, leaf curling) overlap in color and texture and cannot be solved reliably by a simple fixed threshold rule.
- [x] **4. Safe data:** Uses a verified **CC BY 4.0** public dataset of 1,354 real lemon leaf photos (Siam et al., 2024, Mendeley Data `10.17632/44nrn4593f.1`) with zero faces, names, locations of private homes, or personal information.
- [x] **5. Small enough to finish:** One clear classification question on one fruit tree species (`1,354` original images across 9 classes, or grouped into 4 grower care buckets), runnable on free Google Colab or CPU.
- [x] **6. Measurable with numbers:** Evaluated using **Macro-F1**, **Non-Healthy Recall**, and **Validation Accuracy** on a held-out 20% validation set (with a locked 20% test set for Term 3).

---

## 2. Reference Problem Statement (IAIL Official Template)

> **Backyard citrus growers and small community garden caretakers** have a problem with **telling whether stressed lemon tree leaves need water checks, fertilizer/nutrients, or disease/pest treatment** when **inspecting their trees each week during the growing season**.
> We know because **leaves showing yellowing, curling, or spots look very similar to non-experts, and 3 potential growers told us they often guess wrong — watering or spraying unnecessarily instead of fixing the actual cause**.
> Our AI will **classify a single lemon leaf photo into one of 9 health/issue classes (grouped into Healthy, Water Check, Nutrition, or Disease/Pest Treatment)** from **1,354 expert-labeled RGB lemon leaf photos (Siam et al., 2024, CC BY 4.0)**, so that **growers** can **take the right first inspection step early and prevent fruit loss**.
> We will know it works if **in Term 2 our trained model beats the Term 1 majority-class baseline (0.155 validation accuracy, 0.030 macro-F1, 0.000 non-healthy recall) and reaches at least 0.80 macro-F1 and ≥ 0.85 recall on non-healthy leaves on the validation set**.

---

## 3. Sample User Interview Table (Reference Benchmark Only)

> *Notice how every row connects **what the user said** to **a concrete change in our app's requirements or rules** — judges love seeing that link!*

| User *(anonymized)* | What they told us *(reference example)* | What we changed because of it |
| :--- | :--- | :--- |
| **User 1** *(Backyard Meyer lemon tree owner)* | "When leaves turn yellow or drop, I never know if I'm underwatering, overwatering, or missing iron/nitrogen. Last summer I kept adding more water to dry-looking curled leaves and accidentally made root rot worse." | Added the optional **`recently_watered`** input and the **Dry Leaf drainage safety rule**: if the grower watered/had rain in the last 3 days, warn them to check drainage/roots instead of watering more. |
| **User 2** *(Community garden volunteer)* | "New volunteers sometimes see black spots or powdery mould on a few leaves and immediately ask if we should spray pesticide on the whole tree. I'd rather have a quick check that tells them when it's unsure and reminds them to confirm first." | Added the **`confidence < 0.60` → "Not sure"** guardrail and made all disease/pest responses tell the user to inspect nearby leaves and check a local extension guide before spraying anything. |
| **User 3** *(Local plant nursery staff member)* | "People bring blurry phone photos taken in harsh shadows or from five feet away where you can barely see the leaf. Also, catching a sick tree matters way more than an occasional false alarm because pests like spider mites spread fast." | Added **Step 2 input checks** (`.jpg/.jpeg/.png` only, `≥ 64×64` px, `≤ 10 MB`) with retake instructions, and chose **Macro-F1 + Non-Healthy Recall** instead of plain accuracy as our main success metrics. |
