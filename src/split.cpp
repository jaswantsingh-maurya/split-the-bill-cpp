#include "split.hpp"

namespace split {

std::int64_t apply_tip(std::int64_t subtotal_cents, int percent) {
    __int128 tip = (static_cast<__int128>(subtotal_cents) * percent + 50) / 100;
    return subtotal_cents + static_cast<std::int64_t>(tip);
}

std::vector<std::int64_t> split_evenly(std::int64_t total_cents, int people) {
    std::vector<std::int64_t> shares(people);
    std::int64_t base = total_cents / people;
    std::int64_t remainder = total_cents % people;
    for (int i = 0; i < people; ++i) {
        shares[i] = base + (i < remainder ? 1 : 0);
    }
    return shares;
}

} // namespace split