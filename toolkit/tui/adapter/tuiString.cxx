#include <toolkit/tui/adapter/tuiString.h>

TuiString::TuiString(const std::string &string, TuiColor color,
                     const Vector2D<int> &location)
    : string_(string), color_(color), location_(location) {}

TuiString::~TuiString() = default;

const char *const TuiString::string() const { return string_.data(); }

std::string_view TuiString::stringView() const { return string_; }

TuiColor TuiString::color() const { return color_; }

const Vector2D<int> &TuiString::location() const { return location_; }

TuiString TuiString::withString(const std::string &string) const {
  return TuiString(string, color_, location_);
}

TuiString TuiString::withColor(TuiColor color) const {
  return TuiString(string_, color, location_);
}

TuiString TuiString::withLocation(const Vector2D<int> &location) const {
  return TuiString(string_, color_, location);
}
