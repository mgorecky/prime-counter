#pragma once
#include <cstdint>
#include <optional>
#include <string_view>

std::optional<std::int32_t> parseNumber(std::string_view text);
