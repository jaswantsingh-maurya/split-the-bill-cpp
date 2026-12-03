#pragma once
#include <cstdint>
#include <vector>

namespace split {
std::int64_t apply_tip(std::int64_t subtotal_cents, int percent);
std::vector<std::int64_t> split_evenly(std::int64_t total_cents, int people);
}