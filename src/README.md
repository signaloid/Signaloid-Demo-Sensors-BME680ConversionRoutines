# Source Codes

## `main.c`
The main functionality of the application.

## `kernel.c` and `kernel.h`
The compute kernel. It calculates the BME680 conversion routines and
dispatches to either the UxHw® or the Monte Carlo implementation below.

## `bme680-conversion-routines-uxhw.c` and `bme680-conversion-routines-uxhw.h`
The UxHw implementation. It evaluates the conversion routines once on distributional inputs.

## `bme680-conversion-routines-monte-carlo.c` and `bme680-conversion-routines-monte-carlo.h`
The Monte Carlo implementation, used for native runs (`-M`).

## `bme680-conversion-routines-no-os-inputs.h`
Calibration constants for the build without an operating system (`NO_OS_AVAILABLE`).

## `BME680-patched-driver/`
The Bosch BME680 driver with patches that read the raw ADC values from files.

## `utilities.c` and `utilities.h`
These contain utility methods for parsing, setting, and reporting
the usage of demo-specific command-line arguments of C/C++ demo applications.
These methods call similar methods from `common.c` for handling
command-line arguments common to all of our C/C++ demo applications.

## `common.c` and `common.h`
These contain utility methods for parsing, setting, and reporting
the usage of command-line arguments common to all of our C/C++ demo applications,
as well as other methods that we commonly use across our
C/C++ demo applications, e.g., standard methods for I/O handling. These
source files are symlinks to the original files contained in the repository
[Signaloid-Demo-CommonUtilityRoutines](https://github.com/signaloid/Signaloid-Demo-CommonUtilityRoutines)
which is included as a submodule in `submodules/common`.

## `uxhw.c` and `uxhw.h`
These contain methods that implement the probabilistic versions of the methods
in the UxHw API (e.g., `UxHwDoubleGaussDist`) and uses of GNU Scientific Library (GSL)
random number generators to achieve that. This allows for the compatibility of
building our C/C++ demo applications natively (i.e., not on Signaloid cores) by replacing
this API (which one uses by including `uxhw.h`). This approach enables us to
carry out native Monte Carlo executions of our C/C++ demo applications without needing
to make changes to the source code. These source files are symlinks to the original
files contained in the repository
[Signaloid-Demo-UxHwCompatibilityForNativeExecution](https://github.com/signaloid/Signaloid-Demo-UxHwCompatibilityForNativeExecution)
which is included as a submodule in `submodules/compat`.

## `config.mk`
Signaloid cores use this file to identify the source codes they will use when
building the C/C++ demo application.

# To Build Natively on Non-Signaloid Platforms

From the repository root, build with:
```
make local-build
```

This produces the native Monte Carlo executable `demo-native-mc` at the repository
root. Run it from the `inputs/` folder, for example `../demo-native-mc -M 1000`.
See the top-level `README.md` for the dependencies.
