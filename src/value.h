#pragma once
#include <string>
#include <variant>

// A value in our language: null, boolean, number or string.
using Value = std::variant<std::nullptr_t, bool, double, std::string>;