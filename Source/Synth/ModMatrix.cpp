#include "ModMatrix.h"
#include <algorithm>

void ModMatrix::clear() noexcept
{
    for (auto& row : amounts_) row.fill(0.0f);
    srcValues_.fill(0.0f);
    dstSums_.fill(0.0f);
}

void ModMatrix::setAmount(Source src, Destination dst, float amount) noexcept
{
    amounts_[(int)src][(int)dst] = amount;
}

float ModMatrix::getAmount(Source src, Destination dst) const noexcept
{
    return amounts_[(int)src][(int)dst];
}

void ModMatrix::setSourceValue(Source src, float value) noexcept
{
    srcValues_[(int)src] = value;
}

float ModMatrix::getDestinationSum(Destination dst) const noexcept
{
    return dstSums_[(int)dst];
}

void ModMatrix::process() noexcept
{
    dstSums_.fill(0.0f);
    for (int s = 0; s < kSources; ++s)
        for (int d = 0; d < kDests; ++d)
            if (amounts_[s][d] != 0.0f)
                dstSums_[d] += srcValues_[s] * amounts_[s][d];
}
