/**
 * @file SegmentDisplay.cpp
 * @author Sebastian Paulus
 * @date 2026/12/13
 * @brief Implementation of SegmentDisplay (see SegmentDisplay.h).
 */

#include "SegmentDisplay.h"
#include <stdexcept>
#include <utility>

namespace
{
    /// @brief Pads @p pins with unconnected (nullptr) pins up to @p n.
    /// @param pins The pins given.
    /// @param n    Pins in the full layout.
    /// @param what "inputs" or "outputs", for the error message.
    /// @return @p pins, resized to @p n.
    /// @throws std::invalid_argument if more than @p n pins were given.
    std::vector<Net*> padded(std::vector<Net*> pins,
                             std::size_t n,
                             const char* what)
    {
        if (pins.size() > n)
            throw std::invalid_argument(std::string("SegmentDisplay: too many ") + what);
        pins.resize(n, nullptr);
        return pins;
    }
} // namespace

SegmentDisplay::SegmentDisplay(std::vector<Net*> inputs,
                               std::string name,
                               bool decimal_point)
    : Gate(padded(std::move(inputs), decimal_point ? 8 : 7, "inputs"),
           {},
           std::move(name)),
      decimal_point_(decimal_point)
{
}

unsigned SegmentDisplay::litMask() const
{
    unsigned mask = 0;
    for (std::size_t i = 0; i < numInputs(); ++i)
        if (readInput_(i) == LogicValue::HIGH) mask |= 1u << i;
    return mask;
}

const char* SegmentDisplay::typeName() const
{
    return decimal_point_ ? "eightseg" : "sevenseg";
}

void SegmentDisplay::computeOutputs(std::vector<LogicValue>&)
{
}
