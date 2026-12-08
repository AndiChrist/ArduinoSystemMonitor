#pragma once

// Hardware-independent health rules. No Arduino dependencies, so this
// compiles and is unit-tested on the host (pio test -e native).
class Diagnostics {
public:
    static constexpr int MIN_FREE_SRAM_BYTES = 200;

    bool isHealthy(int freeSramBytes) const;
    const char* status(int freeSramBytes) const;
};
