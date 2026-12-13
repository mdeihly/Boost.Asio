#pragma once

#include <cstdint>
#include <string_view>

namespace config {
inline constexpr std::string_view SERVER_ADDRESS{"localhost"};
inline constexpr std::uint16_t SERVER_PORT{5555};
} // namespace config