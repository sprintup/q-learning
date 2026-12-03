# Run the A* project in GitHub Codespaces

> AI-generated quick-start (the full write-up is in [README.md](README.md)).

The dev container in [.devcontainer/devcontainer.json](.devcontainer/devcontainer.json) installs g++, CMake, gdb and GoogleTest and builds the project when the codespace is created. Setup takes a few minutes the first time.

## When the codespace first opens

VS Code may pop up a prompt at the top of the window asking you to select a compiler (a CMake "kit"). **Press <kbd>Esc</kbd> to dismiss it.** You don't need it, because the project is built from the terminal.

## Run the tests and the demo

Open a terminal (**Terminal > New Terminal**, or <kbd>Ctrl</kbd>+<kbd>`</kbd>) and run:

```bash
cd src/cpp/build
./run_tests     # all 22 tests
./run_app       # A* on the 5x5 demo maze
```

Run only some of the tests:

```bash
./run_tests --gtest_filter='MY_AStar.*'            # my A* helper tests
./run_tests --gtest_filter='test_PriorityQueue.*'  # min-heap tests
./run_tests --gtest_filter='Cases/*'               # end-to-end grid cases
```

## Rebuild after changing code

```bash
cd src/cpp/build
make
```

## If `src/cpp/build` doesn't exist

The setup step didn't run. Build it yourself from the repository root:

```bash
cd /workspaces/q-learning
sudo apt-get update && sudo apt-get install -y cmake libgtest-dev
cmake -S src/cpp -B src/cpp/build
cmake --build src/cpp/build
```

Or open the Command Palette (<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd>) and run **Codespaces: Rebuild Container**.

When you're done, stop the codespace at <https://github.com/codespaces> so it doesn't use up your free hours.
