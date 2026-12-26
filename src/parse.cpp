#include "primes/parse.hpp"
#include <charconv>
#include <system_error>

std::optional<std::int32_t> parseNumber(std::string_view text)
{
	std::int32_t value = 0;
	const char* begin = text.data();
	const char* end = begin + text.size();

	const auto [position, error] = std::from_chars(begin, end, value);

	if (error != std::errc{} || position != end)
		return std::nullopt;

	return value;
}