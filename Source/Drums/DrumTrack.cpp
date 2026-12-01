#include "DrumTrack.h"

void DrumTrack::fillStraight(int density) noexcept
{
    clear();
    for (int i = 0; i < numSteps_; i += density)
        active_[i] = true;
}

void DrumTrack::fillOffbeat() noexcept
{
    clear();
    for (int beat : { 4, 12, 20, 28 })
        if (beat < numSteps_)
            active_[beat] = true;
}
