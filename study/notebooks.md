# Study Guide: Jupyter Notebooks & Google Colab

A general introduction to interactive Python notebooks for exploring datasets, building models, and evaluating results.

---

## 1. What Is a Notebook (`.ipynb`)?

A notebook (`.ipynb` file) is an interactive document—like a digital lab notebook—that combines two main types of **cells**:

* **Markdown (text) cells:** Formatted headings, explanations, formulas, and notes describing what you are testing and what you observed.
* **Code cells:** Live Python code that runs **one block at a time** (click the ▶ button or press `Shift + Enter`). Tables, summary statistics, and plots render directly underneath each cell and are saved inside the file.

### Notebooks (`.ipynb`) vs. Python Scripts (`.py`)

| Use Case | Best Format | Why |
| :--- | :--- | :--- |
| **Exploring data & experimenting with models** | Notebook (`.ipynb`) | Load a dataset once in an early cell, then iterate on charts, feature ideas, and models cell by cell while keeping outputs and explanations together. |
| **Reusable app code, pipelines & automated tests** | Python script (`.py`) | Clean version control diffs, easy importing across modules, and straightforward CLI/automated testing. |

---

## 2. Jupyter vs. Google Colab

Both use the **exact same `.ipynb` notebook format**. In fact, **Google Colab is a cloud-hosted version of Jupyter Notebook**. The main difference is where the Python runtime lives:

| Feature | **Jupyter Notebook / JupyterLab** | **Google Colab** |
| :--- | :--- | :--- |
| **Where it runs** | Locally on your own machine (browser UI or inside VS Code) or on your own server | Free in Google's cloud directly inside a web browser |
| **Installation** | Requires local Python + packages (`pip install jupyter pandas scikit-learn matplotlib`) | **Zero install** — common data science libraries (`numpy`, `pandas`, `scikit-learn`, `matplotlib`, `Pillow`, PyTorch) come preinstalled |
| **Compute** | Uses your computer's CPU/GPU | Free cloud CPU, plus free GPU/TPU tiers for heavier ML workloads |
| **Storage & files** | Reads/writes directly to your local folders | Saves notebooks to Google Drive (or exports to GitHub); temporary session storage resets after inactivity |
| **Offline use** | Yes | Requires an internet connection |

---

## 3. Which One Is More Popular?

* **Overall across industry, research, and software engineering:** **Jupyter** (JupyterLab, Jupyter Notebook, and Jupyter notebooks inside VS Code) is more widely used overall. It is the open-source standard behind the `.ipynb` format, and professional teams prefer running Jupyter locally or on dedicated cloud servers where they control private data, Git workflows, and custom environments.
* **For learning, classrooms, tutorials, and quick ML prototypes:** **Google Colab** is often the most popular starting point because anyone with a browser (including Chromebooks) can run Python and access a free GPU in seconds with zero setup.
* **Practical takeaway:** Because Google Colab runs standard Jupyter notebooks (`.ipynb`), learning either one transfers directly to the other. Many people start in **Colab** for convenience and move to **local Jupyter / VS Code** as projects grow.

---

## 4. Essential Notebook Workflow Habits

1. **Run cells with `Shift + Enter`:** Executes the current cell and moves to the next one. Remember that variables stay in memory (the *kernel*) in the order you run cells, not necessarily top-to-bottom.
2. **Always do a clean top-to-bottom check before sharing:**
   * In **Google Colab:** `Runtime → Restart session and run all`
   * In **Jupyter / JupyterLab:** `Kernel → Restart Kernel and Run All Cells`
   This catches hidden bugs caused by deleted cells or out-of-order execution.
3. **Use relative data paths:** Load files relative to the project folder (e.g., `../data/dataset.csv`) instead of hardcoding personal machine paths.
4. **Watch temporary files in Colab:** Files uploaded via the left sidebar disappear when a Colab session times out; keep important data in Google Drive or a Git repository.

---

## 5. Free External Learning Resources

### Getting Started with Google Colab & Jupyter
* **Google Colab Welcome Notebook** *(interactive browser intro)*: https://colab.research.google.com/notebook
* **Try Jupyter in Your Browser** *(official interactive demo, no install or login)*: https://jupyter.org/try-jupyter/notebooks/?path=notebooks/Intro.ipynb
* **Real Python — *Jupyter Notebook: An Introduction*** *(clear step-by-step walkthrough)*: https://realpython.com/jupyter-notebook-introduction/
* **Official Project Jupyter Documentation**: https://docs.jupyter.org/

### Hands-On Data Exploration & Machine Learning in Notebooks
* **Kaggle Learn — *Pandas*** *(free ~4-hour interactive notebook course on loading and exploring datasets)*: https://www.kaggle.com/learn/pandas
* **Kaggle Learn — *Intro to Machine Learning*** *(free ~3-hour hands-on notebook course on splitting data, fitting models, and evaluating performance)*: https://www.kaggle.com/learn/intro-to-machine-learning
* **scikit-learn Official Getting Started Guide** *(core Python ML library for preprocessing, training, and metrics)*: https://scikit-learn.org/stable/getting_started.html
* **Google Machine Learning Crash Course** *(free visual videos and interactive Colab exercises)*: https://developers.google.com/machine-learning/crash-course
