# modm GPIO comparison

Experimental integration of [modm](https://github.com/modm-io/modm) as the
eighth HAL variant. Only its generated GPIO HAL is used, not the modm runtime,
BSP, startup or linker. The common STM32L433 startup, linker, syscall sources
and compiler settings are reused so the full-firmware comparison isolates the
GPIO implementation. The board adapter explicitly enables the required clocks
using CMSIS because modm startup hooks are not executed by the common startup.

The generator is pinned to modm commit
`4c0d1be07ea081bd05905cb7c054f66d6d58e130`. It generates for the STM32L433VC
(LQFP100) to make the synthetic PD6, PE6 and PE7 mappings available, without
changing the MCU family, flash/RAM capacity or register map. The MultiCall
example is a synthetic benchmark, not a pinout for the Nucleo-64 board.

## Generate and build

Install modm's Python/lbuild dependencies following its
[installation instructions](https://modm.io/guide/installation/).
Run from the repository root:

```sh
python3 -m venv MODM/.venv
source MODM/.venv/bin/activate
python -m pip install modm
bash MODM/generate.sh
cmake --preset arm-gcc-release -DCTHAL_ENABLE_MODM=ON
cmake --build --preset arm-gcc-release --parallel
CTHAL_ENABLE_MODM=1 bash MemoryAnalysis.sh
```

For Debug, use the arm-gcc-debug preset with the same option.
The default build and analysis are unchanged and do not need modm.
Generated files and the upstream clone are not committed; upstream licenses
apply to the generated code. An alternate generated directory can be supplied
with the CMake variable and environment variable MODM_GENERATED_DIR (absolute path).
The generated modm CMSIS headers are used for this variant.

The board adapter uses GpioSet to group pins with equal settings, and static
read/set/reset methods for the same input-to-output operation as CPPCTHAL23.
modm's input setup also clears output type and speed, which are irrelevant to
input operation; this difference is intentionally not hidden.

The separate modm CI workflow builds Debug and runs the Release memory analysis.
Validation status: integration draft; generation, ARM compilation and the
resulting instruction/memory counts must be verified before merging.
