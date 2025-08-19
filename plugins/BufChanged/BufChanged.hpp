// PluginBufChanged.hpp
// Eric Sluyter (wondersluyter@gmail.com)

#pragma once

#include "SC_PlugIn.hpp"

namespace BufChanged {

class BufChanged : public SCUnit {
public:
    BufChanged();

    // Destructor
    // ~BufChanged();

private:
    // Calc function
    void next(int nSamples);

    // Member variables
    SndBufUpdates* bufupdates;
    int prevWrites;
};

} // namespace BufChanged
