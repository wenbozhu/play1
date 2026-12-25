# notebooks/

Jupyter / Google Colab notebooks for exploring the dataset and building/evaluating models.

* **`01_explore_and_baseline.ipynb`** — Step 6 data exploration (missing values, class counts, distribution chart, and pixel color stats once local images are extracted) + Step 8 reproducible **60 / 20 / 20** stratified split (`random_state=42`) and `DummyClassifier(strategy="most_frequent")` validation baseline.
* **Term 2 (planned):** `02_train_and_compare.ipynb` — train a tabular color/texture model (scikit-learn) and a lightweight image classifier on `train`, compare against the Term 1 baseline on `val` (leaving `test` locked).
* **Term 3 (planned):** `03_final_test_and_errors.ipynb` — unlock and evaluate the `test` set **once**, run error analysis, and check edge cases.

## Good Habits (IAIL Engineers)
* Run **Restart & Run All** before committing so every cell runs cleanly top-to-bottom.
* Always use `random_state=42` and stratified splitting on **original (unaugmented)** images only.
* Use relative paths (`../data/`), never absolute personal folder paths.
* **Keep the test set untouched until Term 3.**
