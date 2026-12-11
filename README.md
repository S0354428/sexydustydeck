# Dusty Simulation Optimization

Fortran and C++ variants of a dusty-system simulation, including compile-time optimization configurations and timing support.

## Build

Requires Make, gfortran, and a C++ compiler.

```sh
make
```

The Makefile builds baseline executables (`dusty77`, `dusty90`, and `dustycpp`) and optimized variants.

## Optimization variants

| Optimization | Fortran executable | C++ executable |
| --- | --- | --- |
| 1 | `dusty90_1` | `dustycpp_2` |
| 2 | `dusty90_3` | `dustycpp_4` |
| 3 | `dusty90_5` | `dustycpp_6` |
| 4 | `dusty90_7` | `dustycpp_8` |
| 5 | `dusty90_9` | `dustycpp_10` |
| All | `dusty90_all` | `dustycpp_all` |

For example, run optimization 3 with `./dusty90_5` or `./dustycpp_6`.
