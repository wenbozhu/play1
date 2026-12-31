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
| Source | [Where the data came from. Example: synthetic demo data made by the league (`data/plant_pal_demo.csv`)] |
| Licence | [Example: CC BY 4.0 / made by our team / public domain] |
| Size | [Rows and columns. Example: 120 rows, 5 columns] |
| Features (inputs) | [Example: dryness (1-5), days_since_water (0-14), temp_c, sun_hours] |
| Label (what we predict) | [Example: needs_water (yes / no)] |

No private data: see `data/README.md`.

## Baseline score

The simplest possible "model" we must beat (from `notebooks/Term1_Baseline.ipynb`).

- **Baseline:** [Example: majority class (always predicts the most common label)]
- **Validation accuracy:** [Example: 0.58]

## Results table

| Model | Validation score | Notes |
|---|---|---|
| Baseline (majority class) | [0.xx] | Term 1 |
| [Model 1, e.g. decision tree] | [0.xx] | Term 2 |
| [Model 2] | [0.xx] | |

**Final test score:** [filled in Term 3 only - the test set stays untouched until then]

## Error analysis

Look at the examples the model got wrong on the validation set.

- [Example: Most mistakes were plants with dryness 3 - the middle value is hard to call.]
- [What we changed because of it.]

## Responsible AI checklist

- [ ] **Privacy:** no names, faces, contact details or other personal data in our data, code, screenshots or demo.
- [ ] **Bias:** we checked whether the app works worse for some groups or situations, and wrote down what we found.
- [ ] **Credits:** every dataset, library, tutorial and AI tool we used is listed with its licence or link.
- [ ] **Limitations:** we wrote down when the app may be wrong and what users should do then.

## How to run it

```bash
python app/app.py          # run the app
python tests/test_app.py   # run the tests (no pytest needed)
```

Notebooks: open `notebooks/Term1_Baseline.ipynb` in Google Colab or Jupyter (needs pandas and scikit-learn).

## Example inputs and expected outputs

| # | Input | Expected output |
|---|---|---|
| 1 | dryness 5, days 4 | Yes - give your plant some water today. |
| 2 | dryness 1, days 1 | No - your plant is fine. Check again tomorrow. |
| 3 | dryness 3, days 3 | Not sure - check the soil with your finger before watering. |

## Team roles

Use first names or initials only.

| Team member | Role | What they did |
|---|---|---|
| [Initials] | [Example: Data lead] | |
| [Initials] | [Example: App and tests] | |
| [Initials] | [Example: User research and README] | |

## Help and AI we used

Be honest. Using help is fine - hiding it is not.

- People who helped us (role only, e.g. "our coach"): [what they helped with]
- AI tools we used: [which tool, what we asked, what we kept or changed]
- Websites, tutorials or code we copied or adapted: [link and licence]
- If none: "We did not use outside help or AI tools."

## Limitations

- [Example: Trained on 120 synthetic rows, so it may not match real plants.]
- [Example: Does not know the plant type; cactuses need much less water.]

---
*© 2026 International AI Innovators League. Operated by Aziel LLC.*
