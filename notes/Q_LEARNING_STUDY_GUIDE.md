> AI-generated study note — not part of the graded write-up.

# Q-Learning Study Guide

A self-study plan for learning tabular Q-learning, built around the two resources the instructor recommended. The goal is to understand the theory well enough to **write your own Q-learning agent for FrozenLake**, using the tutorial as a reference to check against, not as code to copy.

> This guide documents and points the way. It deliberately does not contain a finished Q-learning implementation.

---

## 1. Instructor-provided resources

| Resource | Link | What to use it for |
|---|---|---|
| Sutton & Barto, *Reinforcement Learning: An Introduction*, 2nd ed. (2018) | [PDF](https://web.stanford.edu/class/psych209/Readings/SuttonBartoIPRLBook2ndEd.pdf) | The theory: MDPs, value functions, Bellman equations, TD learning, Q-learning |
| Gymnasium tutorial: *Solving FrozenLake with Tabular Q-Learning* | [Tutorial](https://gymnasium.farama.org/tutorials/training_agents/frozenlake_q_learning/) | A worked Python example: environment, Q-table, epsilon-greedy, plots |

The instructor named **Chapters 3 and 6** of Sutton & Barto as the best starting points.

---

## 2. Sutton & Barto, Chapter 3: Finite Markov Decision Processes

This chapter defines the problem that Q-learning solves.

| Section | Topic | Why it matters |
|---|---|---|
| 3.1 | The Agent–Environment Interface | States *S*, actions *A*, rewards *R*, transition dynamics *p(s′, r \| s, a)* |
| 3.2 | Goals and Rewards | The reward hypothesis: the agent maximizes cumulative reward |
| 3.3 | Returns and Episodes | Episodic tasks (FrozenLake is one) and the return *G<sub>t</sub>* |
| 3.4 | Unified Notation for Episodic and Continuing Tasks | Discounting with γ |
| 3.5 | Policies and Value Functions | *v<sub>π</sub>(s)*, *q<sub>π</sub>(s, a)*, the Bellman equation |
| 3.6 | Optimal Policies and Optimal Value Functions | *q<sub>\*</sub>* and the Bellman optimality equation, which Q-learning approximates |
| 3.7 | Optimality and Approximation | Why tabular methods only work for small state spaces |
| 3.8 | Summary | Quick review |

### Key concepts and equations

**Discounted return** (eq. 3.8):

```
G_t = R_{t+1} + γ R_{t+2} + γ² R_{t+3} + ...  =  Σ_{k=0}^{∞} γ^k R_{t+k+1}
```

γ (gamma, 0 ≤ γ ≤ 1) is the discount factor. Small γ means short-sighted; γ close to 1 means far-sighted.

**Action-value function**: the expected return from taking action *a* in state *s*, then following policy π:

```
q_π(s, a) = E_π[ G_t | S_t = s, A_t = a ]
```

**Bellman optimality equation for q\*** (eq. 3.20):

```
q*(s, a) = E[ R_{t+1} + γ · max_{a'} q*(S_{t+1}, a') | S_t = s, A_t = a ]
```

Once you know *q\**, the optimal policy is just "in each state, pick the action with the largest *q\*(s, a)*". Q-learning is a way to estimate *q\** from experience without knowing the transition probabilities.

---

## 3. Sutton & Barto, Chapter 6: Temporal-Difference Learning

This chapter introduces learning from individual steps instead of whole episodes, and ends with Q-learning itself.

| Section | Topic | Why it matters |
|---|---|---|
| 6.1 | TD Prediction | TD(0): update a value estimate from one step using a bootstrapped target |
| 6.2 | Advantages of TD Prediction Methods | Why TD beats waiting until the episode ends (Monte Carlo) |
| 6.3 | Optimality of TD(0) | Optional on first pass |
| 6.4 | Sarsa: On-policy TD Control | The on-policy cousin of Q-learning; compare its update with 6.5 |
| **6.5** | **Q-learning: Off-policy TD Control** | **The core algorithm. Read this one most carefully.** |
| 6.6 | Expected Sarsa | A variant that averages over next actions |
| 6.7 | Maximization Bias and Double Learning | Why the `max` in Q-learning overestimates; Double Q-learning |
| 6.8 | Games, Afterstates, and Other Special Cases | Optional |
| 6.9 | Summary | Quick review |

Also look at **Example 6.6, Cliff Walking**, which compares Sarsa and Q-learning on a small grid world very similar to FrozenLake.

### The TD error

```
δ_t = R_{t+1} + γ V(S_{t+1}) − V(S_t)
```

"Target minus current estimate." Every TD method nudges its estimate a fraction α of the way toward the target.

### The Q-learning update (eq. 6.8)

```
Q(S_t, A_t) ← Q(S_t, A_t) + α [ R_{t+1} + γ · max_a Q(S_{t+1}, a) − Q(S_t, A_t) ]
```

| Symbol | Name | Meaning |
|---|---|---|
| α | learning rate (step size) | How far to move toward the target each update (0 < α ≤ 1) |
| γ | discount factor | How much future reward counts |
| R<sub>t+1</sub> | reward | What the environment returned for this step |
| max<sub>a</sub> Q(S<sub>t+1</sub>, a) | best next value | The greedy estimate of what happens next |

When S<sub>t+1</sub> is terminal (a hole or the goal), there is no future, so the `max` term is treated as 0.

### Why it's called off-policy

The agent *behaves* with an exploratory policy (epsilon-greedy), but the update *targets* the greedy policy (the `max`). Sarsa (6.4) instead uses the action actually taken next, which makes it on-policy. Writing the two update rules side by side is a good exercise.

### Epsilon-greedy action selection

With probability ε pick a random action (explore); otherwise pick the action with the highest Q-value (exploit). Ties should be broken randomly, otherwise an all-zeros Q-table always picks action 0. Background: Sutton & Barto 2.2 Action-value Methods and 2.3 The 10-armed Testbed.

### Algorithm outline (from the book's boxed pseudocode in 6.5)

Paraphrased; you turn this into code:

1. Initialize Q(s, a) for all states and actions (zeros is fine).
2. For each episode:
   1. Reset the environment to get the starting state S.
   2. Loop until the episode ends:
      - Choose A from S using epsilon-greedy on Q.
      - Take action A, observe R and S′.
      - Apply the Q-learning update.
      - S ← S′.

---

## 4. The Gymnasium FrozenLake tutorial

Tutorial page: <https://gymnasium.farama.org/tutorials/training_agents/frozenlake_q_learning/> (Gymnasium 1.4.0 docs as of Dec 2026).

### The FrozenLake environment

- **Grid world**: start top-left (S), goal bottom-right (G), frozen tiles (F) and holes (H).
- **State**: a single integer, `row * ncols + col`, so a 4×4 map has 16 states. This is the same flattening idea as the 2-D grid indexing in the A* project.
- **Actions** (4): `0 = LEFT`, `1 = DOWN`, `2 = RIGHT`, `3 = UP`.
- **Reward**: 1 for reaching the goal, 0 everywhere else. Falling in a hole ends the episode with 0.
- **`is_slippery`**: when `True`, the agent moves in the intended direction only 1/3 of the time and slides to a perpendicular direction otherwise. The tutorial uses `is_slippery=False`. Start there, then turn it on.
- Environment docs: <https://gymnasium.farama.org/environments/toy_text/frozen_lake/>

### What the tutorial covers

| Section | Contents |
|---|---|
| Parameters we'll use | A `Params` NamedTuple holding hyperparameters |
| The FrozenLake environment | `gym.make("FrozenLake-v1", is_slippery=..., render_mode="rgb_array", desc=generate_random_map(...))` |
| Creating the Q-table | A `Qlearning` class: zero-filled table of shape (states × actions) and an `update` method implementing eq. 6.8 |
| Running the environment | An `EpsilonGreedy` explorer with random tie-breaking; a training loop over runs and episodes |
| Visualization | Histograms of visited states and actions, heatmap of the learned policy with arrows, reward and step curves |
| Map sizes | Repeats the experiment on 4×4, 7×7, 9×9, and 11×11 maps |

### Tutorial hyperparameters

| Parameter | Value | Notes |
|---|---|---|
| `total_episodes` | 2000 | Episodes per run |
| `learning_rate` (α) | 0.8 | High, which works because `is_slippery=False` makes the world deterministic |
| `gamma` (γ) | 0.95 | |
| `epsilon` (ε) | 0.1 | Fixed, no decay |
| `n_runs` | 20 | Q-table is reset each run; results are averaged |
| `proba_frozen` | 0.9 | Probability a random tile is frozen rather than a hole |
| `seed` | 123 | |
| `is_slippery` | False | |

### Tutorial findings worth knowing

- DOWN and RIGHT dominate, since the goal is bottom-right.
- Bigger maps converge more slowly: 4×4 is quick, while 7×7, 9×9, and 11×11 take roughly 300, 800, and 1800 episodes.
- Above about 11×11, plain epsilon-greedy struggles, because the only reward is far away and rarely found by random exploration.
- Fewer frozen tiles (`proba_frozen` < 0.9) make it even harder to ever see a reward.

---

## 5. Suggested study path

Each step has a checkpoint so you know when you're ready to move on.

### Step 1: Read Chapter 3 (sections 3.1–3.6)
- Checkpoint: explain in your own words what *q\*(s, a)* means, and why knowing it gives you the optimal policy.
- Exercise: for a 4×4 non-slippery FrozenLake, write down the states, actions, and rewards as an MDP.

### Step 2: Read Chapter 6 (6.1, 6.2, 6.4, 6.5, then Example 6.6)
- Checkpoint: write the Sarsa and Q-learning updates from memory and point out the one term that differs.
- Exercise: by hand, apply one Q-learning update with α = 0.5, γ = 0.9, Q all zeros, and a step that reaches the goal (R = 1). Then do a second update for the step just before it.

### Step 3: Explore the environment, no learning yet
- Create `FrozenLake-v1` with a 4×4 map, call `reset()`, take random actions with `env.action_space.sample()`, and print the state, reward, `terminated`, and `truncated` values.
- Checkpoint: you can predict the next state number from the current state and action on a non-slippery map.

### Step 4: Write your own Q-learning agent
Build the pieces yourself, roughly in this order, testing each one before moving on:
1. A Q-table (a NumPy array of shape `(n_states, n_actions)`).
2. An epsilon-greedy action chooser with random tie-breaking.
3. An update function implementing eq. 6.8, including the terminal-state case.
4. A training loop over episodes that records the total reward and number of steps per episode.
5. A greedy evaluation: run with ε = 0 and report the success rate.

Only after yours works, read the tutorial's `Qlearning` and `EpsilonGreedy` classes and compare.

Small unit tests help here, as they did with the A* project. For example, test that one update on a hand-picked transition gives the value you computed in Step 2.

### Step 5: Reproduce and extend the tutorial's results
- Plot reward per episode and steps per episode.
- Print the greedy policy as an arrow grid and check it makes sense.
- Try 7×7 and 9×9 maps.

### Step 6: Experiments
- Turn on `is_slippery=True`. Why does α = 0.8 now behave poorly? Try smaller α and more episodes.
- Add epsilon decay (start near 1.0, decay toward a small floor).
- Vary γ and watch how the learned values change.
- Implement Sarsa (6.4) and compare with Q-learning, as in Example 6.6.
- Stretch: Double Q-learning (6.7).

---

## 6. Environment setup

The tutorial is Python (NumPy + Gymnasium), unlike the C++ A* project.

### Python and packages

Use Python 3.10 or newer. From the project folder:

```bash
python -m venv .venv
# Windows (PowerShell):
.venv\Scripts\Activate.ps1
# macOS / Linux:
source .venv/bin/activate

pip install "gymnasium[toy-text]" numpy pandas matplotlib seaborn tqdm
```

- `gymnasium[toy-text]` pulls in `pygame`, which FrozenLake needs for rendering. For pure training without rendering, plain `gymnasium` is enough.
- `pandas`, `seaborn`, and `tqdm` are only used by the tutorial's plotting and progress bars.

Quick check that it installed:

```bash
python -c "import gymnasium as gym; env = gym.make('FrozenLake-v1'); print(env.observation_space, env.action_space)"
```

This should print `Discrete(16) Discrete(4)`.

### Gymnasium API notes (differs from older Gym tutorials)

- `reset()` returns `(observation, info)`, not just the observation.
- `step(action)` returns **five** values: `(observation, reward, terminated, truncated, info)`. The episode is over when `terminated or truncated`.
- Use `gymnasium`, not the old `gym` package. Many online examples still use the old 4-value `step()`.
- Pass `seed=` to `reset()` for reproducible runs.

### Rendering

- `render_mode="human"` opens a pygame window (slow; use only to watch a few episodes).
- `render_mode="rgb_array"` returns frames for matplotlib, which is what the tutorial uses.
- `render_mode="ansi"` prints a text grid, handy in a terminal.

### Suggested folder layout

```
q_learning/
├── README.md            ← this file
├── frozenlake_q.py      ← your implementation
├── tests/               ← optional unit tests (pytest)
└── plots/               ← saved figures
```

A Jupyter notebook also works well for the exploration and plotting steps (`pip install notebook`, or use VS Code's notebook support).

---

## 7. Further references

- Gymnasium FrozenLake environment docs: <https://gymnasium.farama.org/environments/toy_text/frozen_lake/>
- Gymnasium basic usage (the `reset` / `step` API): <https://gymnasium.farama.org/introduction/basic_usage/>
- Watkins & Dayan (1992), "Q-learning", *Machine Learning* 8: the original convergence proof, cited in Sutton & Barto 6.5.
