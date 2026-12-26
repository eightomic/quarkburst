# QuarkBurst

[![QuarkBurst](quarkburst.jpg)](https://github.com/eightomic/quarkburst)

QuarkBurst (as a [proprietary](mailto:eightomic@proton.me) product of [Eightomic](https://eightomic.github.io)) is the evolved stateful PRNG (non-cryptographic) that has a Weyl-based period of at least 2⁶⁴, excellent non-cryptographic output quality, low-footprint implementation (efficient memory usage and small code size), no division/modulus/multiplication operators, reversibility (state rewinding) and ultra-fast speed (relative to the aforementioned constraints).

Each mention of QuarkBurst refers to each of the following 16 variants individually (`quarkburst32x1_light`, `quarkburst32x1_heavy`, `quarkburst32x2_light`, `quarkburst32x2_heavy`, `quarkburst32x4_light`, `quarkburst32x4_heavy`, `quarkburst32x8_light`, `quarkburst32x8_heavy`, `quarkburst64x1_light`, `quarkburst64x1_heavy`, `quarkburst64x2_light`, `quarkburst64x2_heavy`, `quarkburst64x4_light`, `quarkburst64x4_heavy`, `quarkburst64x8_light` and `quarkburst64x8_heavy`) [implemented in C](quarkburst.c) (requiring the `stdint.h` header to define unsigned integral types for both a 32-bit `uint32_t` and a 64-bit `uint64_t`).

`light` QuarkBurst bitstreams passed SmokeRand 0.53 `smokerand express` (`stdin32` for `quarkburst32` variants and `stdin64` for `quarkburst64` variants) and TestU01 1.2.3 SmallCrush.

`heavy` QuarkBurst bitstreams passed Dieharder 3.31.1 `dieharder -Y 1 -a -g 200 -k 2`, NIST STS 2.1.2 100-bitstream `assess 1000000`, PractRand 0.96 `RNG_test stdin -tlmin 1KB -tlmax 16TB -te 0 -tf 1`, SmokeRand 0.53 `smokerand full` (`stdin32` for `quarkburst32` variants and `stdin64` for `quarkburst64` variants) and TestU01 1.2.3 BigCrush.

Each of the following speed benchmark results (with `gcc -O0` from an AMD A4-9120C) log the fastest process execution speed (in milliseconds) among several repetitions of generating 100 million pseudorandom output integers (`uint32_t` for `quarkburst32` variants and `uint64_t` for `quarkburst64` variants) in a blocking loop.

The `quarkburst64x1_light` function transitions the state in a `struct quarkburst64x1_light_state` instance to generate and return a deterministic pseudorandom `uint64_t` integer. Each state variable (`a` and `b`) in a `struct quarkburst64x1_light_state` instance must be seeded before generating a deterministic `quarkburst64x1_light` bitstream.

The `quarkburst64x1_heavy` function transitions the state in a `struct quarkburst64x1_heavy_state` instance to generate a deterministic pseudorandom `uint64_t` integer (assigned to the `c` state variable). Each state variable (`a`, `b` and `c`) in a `struct quarkburst64x1_heavy_state` instance must be seeded before generating a deterministic `quarkburst64x1_heavy` bitstream (that must discard the first 3 `quarkburst64x1_heavy` results at least).

```
                             Elapsed   Mixing/Output/State Bits

quarkburst64x1_light         682ms     128
quarkburst64x1_heavy         799ms     192
biski64                      944ms     384
xoshiro256_plus              979ms     384
xoroshiro128_plus            1009ms    320
jsf64_2rotate                1016ms    320
sfc64                        1052ms    384
jsf64_3rotate                1060ms    320
pcg_oneseq_64_rxs_m_xs_64    1224ms    192
pcg64_dxsm                   2060ms    384
pcg_oneseq_64_xsl_rr_rr_64   2726ms    256
```

The `quarkburst64x2_light` function transitions the state in a `struct quarkburst64x2_light_state` instance to generate 2 deterministic pseudorandom `uint64_t` integers in the `output` array. Each single-letter state variable (`a` and `b`) in a `struct quarkburst64x2_light_state` instance must be seeded before generating a deterministic `quarkburst64x2_light` bitstream.

The `quarkburst64x2_heavy` function transitions the state in a `struct quarkburst64x2_heavy_state` instance to generate 2 deterministic pseudorandom `uint64_t` integers in the `output` array. Each single-letter state variable (`a`, `b` and `c`) in a `struct quarkburst64x2_heavy_state` instance must be seeded before generating a deterministic `quarkburst64x2_heavy` bitstream (that must discard the first 3 `quarkburst64x2_heavy` results at least).

```
                         Elapsed   Mixing/Output/State Bits

quarkburst64x2_light     463ms     256
quarkburst64x2_heavy     544ms     320
aesdec2 (-maes -msse2)   637ms     512
aesdec2 (-maes -msse3)   645ms     512
aesdec2 (-maes -msse4)   677ms     512
```

The `quarkburst64x4_light` function transitions the state in a `struct quarkburst64x4_light_state` instance to generate 4 deterministic pseudorandom `uint64_t` integers in the `output` array. Each single-letter state variable (`a` and `b`) in a `struct quarkburst64x4_light_state` instance must be seeded before generating a deterministic `quarkburst64x4_light` bitstream.

The `quarkburst64x4_heavy` function transitions the state in a `struct quarkburst64x4_heavy_state` instance to generate 4 deterministic pseudorandom `uint64_t` integers in the `output` array. Each single-letter state variable (`a`, `b`, `c` and `d`) in a `struct quarkburst64x4_heavy_state` instance must be seeded before generating a deterministic `quarkburst64x4_heavy` bitstream (that must discard the first 4 `quarkburst64x4_heavy` results at least).

```
                             Elapsed   Mixing/Output/State Bits

quarkburst64x4_light         384ms     384
quarkburst64x4_heavy         450ms     512
shishua_half_sse4 (-msse4)   1491ms    2688
shishua_half_sse2 (-msse2)   1666ms    2688
shishua_half_sse3 (-msse3)   1675ms    2688
shishua_half_avx2 (-mavx2)   2170ms    4864
shishua_half                 2504ms    1984
```

The `quarkburst64x8_light` function transitions the state in a `struct quarkburst64x8_light_state` instance to generate 8 deterministic pseudorandom `uint64_t` integers in the `output` array. Each single-letter state variable (`a`, `b` and `c`) in a `struct quarkburst64x8_light_state` instance must be seeded before generating a deterministic `quarkburst64x8_light` bitstream.

The `quarkburst64x8_heavy` function transitions the state in a `struct quarkburst64x8_heavy_state` instance to generate 8 deterministic pseudorandom `uint64_t` integers in the `output` array. Each single-letter state variable (`a`, `b`, `c` and `d`) in a `struct quarkburst64x8_heavy_state` instance must be seeded before generating a deterministic `quarkburst64x8_heavy` bitstream (that must discard the first 4 `quarkburst64x8_heavy` results at least).

```
                        Elapsed   Mixing/Output/State Bits

quarkburst64x8_light    286ms     704
quarkburst64x8_heavy    320ms     768
shishua_avx2 (-mavx2)   824ms     7424
shishua_sse4 (-msse4)   825ms     3840
shishua_sse3 (-msse3)   919ms     3840
shishua_sse2 (-msse2)   923ms     3840
shishua                 1483ms    3456
```

`quarkburst32x1_light`, `quarkburst32x1_heavy`, `quarkburst32x2_light`, `quarkburst32x2_heavy`, `quarkburst32x4_light`, `quarkburst32x4_heavy`, `quarkburst32x8_light` and `quarkburst32x8_heavy` aren't developed yet.
