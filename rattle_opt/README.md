# One scalar xorshift128+ step

For every pair of 64-bit state words, the model proves the next state and the draw modulo 2⁶⁴. The proof covers one step. It leaves the jump polynomial, shuffle algorithm and native C implementation outside the proof.

The separate C drivers in `followup/` time the public functions and check permutations and jump states against a reference.

## Check the proof

Use x86-64 Linux with AVX2. Place a [Rattlecage checkout](https://github.com/offlineartisan/rattlecage/tree/d285cdd4c5231128eba8f32f5b53975c2ab8dfca) named `rattlecage` beside this repository. Follow its [toolchain instructions](https://github.com/offlineartisan/rattlecage/blob/d285cdd4c5231128eba8f32f5b53975c2ab8dfca/README.md#building-the-toolchain) first. From this repository's root on the proof branch, run the following commands with Bazel 9.3.1.

```sh
cd rattle_opt
bazel build //:steps
bazel test //:steps_test
bazel build //:libsteps.so
```

The first build checks the step theorem. The test runs the examples. The final build produces a shared library for native comparisons. The theorem does not cover the specialized shared object or the C patch.
