# App Design Sheet (Step 7 Draft)

> **Official template to submit:** Download and fill in the official PDF at https://iaileague.org/kits/app-design-sheet.pdf, then save the completed PDF as `docs/app-design-sheet.pdf` (and include it in your Coach Portal submission).
> For **AI Engineers**, the App Design Sheet also serves as your 5-step architecture diagram (`Input → Checks → Model → Rules → Response`), and the rules/responses should be implemented as Python functions with unit tests (see `app/leaf_care_rules.py` and `tests/test_app_rules.py`).

---

## Architecture Overview (5 Steps)

```text
[1. Input]        User uploads/selects a fruit tree leaf photo (+ optional soil-moisture note)
     │
     ▼
[2. Checks]       Validate file exists, allowed extension (.jpg/.jpeg/.png), readable RGB image,
                  dimensions >= 64×64 px, file size <= 10 MB
     │
     ▼
[3. Model]        Team's own trained model predicts class probabilities
                  (Term 1: DummyClassifier baseline; Term 2–3: trained image/feature model;
                   NEVER calls external AI services like ChatGPT API)
     │
     ▼
[4. Rules]        - If top probability < 0.60 -> "Not sure" retake guidance
                  - If predicted class == Dry Leaf -> remind user to check soil moisture
                    before watering (photo alone cannot rule out overwatering/root rot)
                  - If predicted class is a disease/pest -> advise isolating/confirming
                    symptoms before applying any chemical treatment
     │
     ▼
[5. Response]     Clear, honest, actionable message + confidence score + next check
```

---

## Box 1: Users and Screen
* **Who uses it:** `[TODO — Team: refine based on your 3 user interviews, e.g., backyard citrus growers, community garden volunteers, or family fruit tree owners checking leaves on a laptop or phone.]`
* **Screen / Front-end sketch:**
  * **Term 1–2 (Core):** Command-line / Colab notebook prompt where the user supplies a leaf image path (and optional yes/no `"Was the tree watered or rained on in the last 3 days?"`).
  * **Term 2–3 (Optional "Go Further"):** Simple Streamlit or Gradio upload page with:
    1. Image upload box (`Upload a clear photo of one leaf`)
    2. Optional checkbox (`Soil feels dry 2 inches down?`)
    3. `Check Leaf` button
    4. Result panel showing predicted condition, confidence %, and next-step care note.

---

## Box 2: Inputs
| Input | Type | Allowed Values / Constraints | Required? |
| :--- | :--- | :--- | :--- |
| `image_path` (leaf photo) | Image file (`.jpg`, `.jpeg`, `.png`) | Readable file, ≤ 10 MB, width & height ≥ `64 px` (ideally one centered leaf in even light) | Yes |
| `recently_watered` | Boolean (`True`, `False`, or `None`) | Optional grower context: watered or rained in last 3 days | No |

---

## Box 3: Rules Around the AI
1. **Pre-model Input Checks (`validate_image_input`):**
   * Reject missing files, unsupported extensions (e.g., `.pdf`, `.txt`, `.gif`), files > 10 MB, or images smaller than `64×64` px.
   * Never pass invalid input to the model.
2. **Low-Confidence ("Not Sure") Rule (`apply_care_rules`):**
   * If `confidence < 0.60`, do **not** recommend a specific treatment or fertilizer; ask the user to retake a focused photo in even daylight against a plain background.
3. **Dry-Leaf / Watering Safety Rule:**
   * If prediction is `Dry Leaf` and `recently_watered` is `True`, warn that drooping/drying after recent watering can indicate overwatering or root issues and advise checking drainage before adding more water.
   * Otherwise, advise checking soil moisture 2 inches deep before watering.
4. **Disease / Pest Treatment Safety Rule:**
   * Recommend inspecting multiple leaves and confirming the specific disease/pest (e.g., via a local extension guide or garden expert) before spraying any fungicide or pesticide.
5. **Honest Scope Disclaimer:**
   * Clearly state which fruit tree species the model was trained on (e.g., lemon leaves) and that it is an educational decision-aid, not a guaranteed agricultural diagnosis.

---

## Box 4: Responses
| Scenario | Exact Message Returned |
| :--- | :--- |
| Unsupported file type | `"Please upload a .jpg, .jpeg, or .png photo of a single leaf."` |
| File missing / unreadable | `"We could not open that image file. Please check the file and try again."` |
| Image too small (`< 64×64`) | `"This image is too small to inspect clearly. Please upload a sharper photo (at least 64x64 pixels)."` |
| Low confidence (`< 0.60`) | `"Not sure about this leaf photo. Please retake the picture in bright, even light with one leaf centered."` |
| `Healthy Leaf` | `"This leaf looks healthy. Keep up your regular watering and inspection routine."` |
| `Deficiency Leaf` | `"Possible nutrient deficiency detected. Check leaf yellowing patterns across several leaves and consider a balanced citrus/fruit-tree fertilizer or soil test."` |
| `Dry Leaf` (not recently watered / unknown) | `"Possible water or heat stress (dry leaf). Check soil moisture 2 inches below the surface before watering deeply."` |
| `Dry Leaf` (recently watered = True) | `"Dry leaf signs detected, but you noted recent watering/rain. Check soil drainage and roots before adding more water."` |
| Disease / pest class (e.g., `Citrus Canker`, `Spider Mites`, etc.) | `"Possible <label> detected. Inspect nearby leaves to confirm symptoms and consult a local gardening extension guide before applying treatment."` |

---

## Box 5: Tests
Automated rule tests live in [tests/test_app_rules.py](../tests/test_app_rules.py):
1. `test_rejects_unsupported_extension`: `notes.txt` → returns `"Please upload a .jpg, .jpeg, or .png photo of a single leaf."`
2. `test_rejects_too_small_image`: `32×32` image → returns `"This image is too small to inspect clearly..."`
3. `test_rejects_oversized_file`: `> 10 MB` file → returns clear file-size error message.
4. `test_low_confidence_returns_not_sure`: any label with probability `0.45` → returns `"Not sure..."` response.
5. `test_healthy_leaf_response`: `Healthy Leaf` (confidence `0.90`) → returns healthy guidance.
6. `test_deficiency_leaf_response`: `Deficiency Leaf` (confidence `0.85`) → returns nutrition guidance.
7. `test_dry_leaf_checks_recent_watering`: `Dry Leaf` with `recently_watered=False` vs. `recently_watered=True` → triggers the appropriate soil/drainage rule.
8. `test_disease_or_pest_response`: `Citrus Canker` (confidence `0.88`) → returns confirmation + cautious treatment guidance.
9. **Model evaluation tests:** Validation accuracy, Macro-F1, and non-healthy recall in Term 1 & Term 2; locked test-set evaluation **once** in Term 3.
