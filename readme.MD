README — Dusty Project

How to Compile:
- Run `make` to build all executables.
- This produces:
  - Baseline versions: dusty77, dusty90, dustycpp
  - Fortran optimized versions: dusty90_1, dusty90_3, dusty90_5, dusty90_7, dusty90_9
  - C++ optimized versions: dustycpp_2, dustycpp_4, dustycpp_6, dustycpp_8, dustycpp_10

Optimization Mapping (as described in the report):
- Each optimization number corresponds to one Fortran and one C++ executable:
  Opt 1 → dusty90_1  / dustycpp_2
  Opt 2 → dusty90_3  / dustycpp_4
  Opt 3 → dusty90_5  / dustycpp_6
  Opt 4 → dusty90_7  / dustycpp_8
  Opt 5 → dusty90_9  / dustycpp_10
  AlOpt → dusty90_all/ dustycpp_all

Example (Optimization 3):
- Fortran version: ./dusty90_5
- C++ version:     ./dustycpp_6
