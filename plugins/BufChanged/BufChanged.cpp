// PluginBufChanged.cpp
// Eric Sluyter (wondersluyter@gmail.com)

#include "SC_PlugIn.hpp"
#include "BufChanged.hpp"

static InterfaceTable* ft;

namespace BufChanged {

BufChanged::BufChanged() {
    World* world = mWorld;
    float fbufnum = in0(0);
    uint32 bufnum = (uint32)fbufnum;

    SndBuf *buf = world->mSndBufs + bufnum;
    bufupdates = world->mSndBufUpdates + bufnum;
    prevWrites = bufupdates->writes;

    if (!buf->data) {
        if (world->mVerbosity > -1) {
            Print("FFTBase_Ctor error: Buffer %i not initialised.\n", bufnum);
        }
        //return 0;
    }

    mCalcFunc = make_calc_function<BufChanged, &BufChanged::next>();
    next(1);
}

void BufChanged::next(int nSamples) {
    float* outbuf = out(0);
    float outval = 0;
    if (prevWrites != bufupdates->writes) {
        outval = 1;
        prevWrites = bufupdates->writes;
    }
    for (int i = 0; i < nSamples; ++i) {
        outbuf[i] = outval;
    }
}

} // namespace BufChanged

PluginLoad(BufChangedUGens) {
    // Plugin magic
    ft = inTable;
    registerUnit<BufChanged::BufChanged>(ft, "BufChanged", false);
}
