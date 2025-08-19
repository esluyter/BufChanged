// PluginBufChanged.cpp
// Eric Sluyter (wondersluyter@gmail.com)

#include "SC_PlugIn.hpp"
#include "BufChanged.hpp"

static InterfaceTable* ft;

namespace BufChanged {

BufChanged::BufChanged() {
    mCalcFunc = make_calc_function<BufChanged, &BufChanged::next>();
    next(1);
}

void BufChanged::next(int nSamples) {

    // Audio rate input
    const float* input = in(0);

    // Control rate parameter: gain.
    const float gain = in0(1);

    // Output buffer
    float* outbuf = out(0);

    // simple gain function
    for (int i = 0; i < nSamples; ++i) {
        outbuf[i] = input[i] * gain;
    }
}

} // namespace BufChanged

PluginLoad(BufChangedUGens) {
    // Plugin magic
    ft = inTable;
    registerUnit<BufChanged::BufChanged>(ft, "BufChanged", false);
}
