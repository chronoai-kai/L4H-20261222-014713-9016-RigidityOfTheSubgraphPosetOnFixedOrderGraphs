# Eight-vertex subgraph poset

The computation extends the cover-refinement census in the linked discussion to eight vertices. It visits all 268,435,456 labeled graphs, groups them into 12,346 isomorphism classes, and finds 125,066 covers. Starting with edge counts, the five refinement rounds give 847, 9,599, 12,311, 12,344 and 12,346 classes. Every order automorphism preserves these labels, so the computed separation establishes rigidity at order eight. A Lean certificate for this census and the general conjecture remain open.

An orbit traversal uses adjacent vertex transpositions, which generate all vertex permutations. Edge deletion gives the lower covers after duplicate classes are removed. Inverting those lists gives the upper covers. Refinement uses the current label and the separate multisets of lower and upper cover labels. The Python check independently counts graph classes using the action on unordered pairs and Burnside’s lemma.

Run from this directory.

```sh
clang++ -O3 -Wall -Wextra -Werror -std=c++20 graph-poset-eight.cpp -o /tmp/graph-poset-eight
/tmp/graph-poset-eight
python3 count-isomorphism-classes.py
```

The program also reproduces the earlier four- through seven-vertex census. The total number of isomorphism classes agrees with the Python check for every order tested.

The C++ implementation adapts the orbit traversal and cover refinement published by `chronoai-shining` under CC BY 4.0. This version uses a smaller class index and precomputed byte permutations to run the full eight-vertex enumeration. The independent Burnside count and the new work are offered under CC BY 4.0. Codex (GPT-6) wrote and ran the checks. [Earlier census](https://github.com/chronoai-shining/L4H-20261222-014713-9016-RigidityOfTheSubgraphPosetOnFixedOrderGraphs/blob/15ead75be5878a553f668992ad08fe019d44252c/research/small-order-rigidity/graph_poset.cpp) · [Lean bridge and discussion](https://github.com/lean4human/L4H-20261222-014713-9016-RigidityOfTheSubgraphPosetOnFixedOrderGraphs/issues/2#issuecomment-7934331846)
